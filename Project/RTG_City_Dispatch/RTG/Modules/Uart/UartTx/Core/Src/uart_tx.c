/**
 ******************************************************************************
 * @file           : uart_tx.c
 * @brief          : Main entry point and public API of the UART TX module.
 *
 * ============================================================================
 *                      UART TX MODULE ARCHITECTURE OVERVIEW
 * ============================================================================
 * This module provides non-blocking, thread-safe UART transmission over
 * USART3 Normal-mode DMA (DMA1_Stream3) using FreeRTOS and the LwRB circular
 * ring buffer library:
 *
 *   [RTG_PRINTF / Formatted] --> [UartTx_Printf()] --+
 *   [Text / Binary Buffers]  --> [UartTx_Send()]   --+--> [FreeRTOS Command Queue]
 *                                                                   |
 *                                                                   v  (peek & drain)
 *                                                         [UartTx_Task (Gate-keeper)]
 *                                                                   |
 *                                                                   v  (lwrb_write / linear read)
 *                                                           [LwRB Ring Buffer]
 *                                                                   |
 *                                                                   v  (D-Cache clean + Normal DMA)
 *                                                        [USART3 Hardware TX Pin]
 *                                                                   ^
 *                                                                   |  (HAL_UART_TxCpltCallback
 *                                                                   +-- gives DMA binary semaphore)
 *
 * Input Paths:
 * - Formatted Text (UartTx_Printf / RTG_PRINTF):
 *   Formats variable arguments on the caller's stack using vsnprintf() (zero
 *   newlib malloc overhead, immediate output even without '\n') and enqueues
 *   the resulting bytes via UartTx_Send(). Standard blocking printf() in
 *   io_tools.c is reserved for early pre-scheduler boot and fatal error hooks.
 * - Direct Text / Raw Binary Payloads (UartTx_Send):
 *   Accepts a pointer and explicit byte count (`len`) and copies with memcpy(),
 *   so both ASCII buffers and raw binary frames containing embedded 0x00 bytes
 *   are transmitted intact without C-string NUL-termination truncation.
 *
 * How It Works:
 * 1. Lock-Free LwRB Ownership (Gate-keeper Pattern):
 *    Multiple tasks can call UartTx_Send() simultaneously. Each call copies its
 *    payload into a UartTx_QueueMsg_t item and pushes it to the FreeRTOS queue.
 *    Unlike direct multi-threaded LwRB designs that must disable interrupts
 *    around DMA start (e.g. usart_tx_debug_rtos_F4), here ONLY UartTx_Task ever
 *    reads or writes LwRB, so zero critical sections are needed on LwRB.
 *
 * 2. Message Coalescing & Loss-less Back-pressure:
 *    While DMA is actively transmitting a block on the wire, UartTx_Task sleeps
 *    on the DMA completion binary semaphore and incoming logs accumulate in the
 *    queue (blocking callers via portMAX_DELAY if the queue becomes full).
 *    When DMA finishes, UartTx_Task skips the transmitted bytes in LwRB and
 *    drains multiple queued messages together into LwRB so they go out in a
 *    single contiguous DMA burst.
 *
 * 3. Cortex-M7 D-Cache Coherency:
 *    Because the LwRB buffer resides in cacheable SRAM1 on STM32F7, the task
 *    cleans the relevant 32-byte D-Cache lines right before starting DMA so the
 *    DMA controller always reads fresh data from physical RAM.
 ******************************************************************************
 */

/* Includes ------------------------------------------------------------------*/
#include "uart_tx.h"
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include "FreeRTOS.h"
#include "queue.h"
#include "lwrb.h"
#include "uart_tx_in_queue.h"
#include "uart_tx_out_semaphore.h"
#include "uart_tx_task.h"


/* Private defines -----------------------------------------------------------*/

/* Private macros ------------------------------------------------------------*/

/* Private typedef -----------------------------------------------------------*/

/* Ring buffer for TX data */
static lwrb_t  uart_tx_lwrb;
static uint8_t uart_tx_buff_data[UART_TX_RING_BUFF_SIZE] = {0};


/* Private constants ---------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

/* Private function prototypes -----------------------------------------------*/

/* Private functions ---------------------------------------------------------*/

/* Exported functions --------------------------------------------------------*/

/**
 * @brief  Initializes all UART TX module resources in dependency order:
 *         LwRB buffer -> Command Queue -> DMA Binary Semaphore -> Gatekeeper Task.
 * @retval true if initialization succeeded, false on any allocation error.
 */
bool UartTx_Init(void)
{
	static bool initialized = false;

    if (initialized != false)
    {
        return false;
    }

    /* Initialize LwRB circular ring buffer with its static backing array */
    if (lwrb_init(&uart_tx_lwrb, uart_tx_buff_data, UART_TX_RING_BUFF_SIZE) == 0U)
    {
        return false;
    }

    /* Create the FreeRTOS command queue that buffers incoming print requests */
    if (UartTx_InQueue_Init() == false)
    {
        return false;
    }

    /* Create the binary semaphore signaled by DMA TX complete ISR */
    if (UartTx_OutSemaphore_Init() == false)
    {
        return false;
    }

    /* Spawn the gate-keeper task that drains the queue and drives UART TX DMA */
    if (UartTx_Task_Init() == false)
    {
        return false;
    }

    initialized = true;
    return initialized;
}


/**
 * @brief  Formats a printf-style string on the stack via vsnprintf() and
 *         enqueues it for asynchronous UART TX DMA transmission.
 * @param  format: Null-terminated printf format string (must not be NULL).
 * @param  ...:    Variable arguments matching `format`.
 * @retval true if formatted and enqueued successfully, false otherwise.
 */
bool UartTx_Printf(const char *format, ...)
{
    QueueHandle_t tx_queue_handle = UartTx_InQueue_GetHandle();
    if ((format == NULL) || (tx_queue_handle == NULL))
    {
        return false;
    }

    UartTx_QueueMsg_t queue_msg = {0};
    va_list args;

    va_start(args, format);
    int written = vsnprintf(queue_msg.data, sizeof(queue_msg.data), format, args);
    va_end(args);

    if (written <= 0)
    {
        return false;
    }

    /* Clamp length if vsnprintf truncated the formatted string */
    queue_msg.cmd = UART_TX_CMD_PRINT;
    queue_msg.len = ((size_t)written >= sizeof(queue_msg.data))
                  ? (uint16_t)(sizeof(queue_msg.data) - 1U)
                  : (uint16_t)written;

    return (xQueueSend(tx_queue_handle, &queue_msg, portMAX_DELAY) == pdPASS);
}

/**
 * @brief  Validates and enqueues a data buffer for asynchronous UART TX.
 *         Copies the payload onto a local queue message struct so the caller
 *         can immediately reuse or free its buffer upon return.
 * @param  data: Pointer to source bytes to transmit.
 * @param  len:  Number of bytes to transmit (1 .. UART_TX_MAX_MSG_LEN).
 * @retval true if message was queued, false if arguments/state are invalid.
 */
bool UartTx_Send(const char *data, uint16_t len)
{
    QueueHandle_t tx_queue_handle = UartTx_InQueue_GetHandle();

    /* Validate input parameters and queue initialization state */
    if ((data == NULL) || (tx_queue_handle == NULL) || (len == 0U) || (len > UART_TX_MAX_MSG_LEN))
    {
        return false;
    }

    /* Populate command packet on stack to pass by copy into FreeRTOS queue */
    UartTx_QueueMsg_t queue_msg = {0};
    queue_msg.cmd = UART_TX_CMD_PRINT;
    queue_msg.len = len;
    memcpy(queue_msg.data, data, len);

    /* Push to queue; blocks caller if queue is full to avoid dropping messages */
    BaseType_t send_result = xQueueSend(tx_queue_handle, &queue_msg, portMAX_DELAY);
    if (send_result != pdPASS)
    {
        return false;
    }

    return true;
}


/**
 * @brief  Provides access to the LwRB ring buffer instance for the TX task.
 * @retval Pointer to uart_tx_Lwrb.
 */
lwrb_t* UartTx_Lwrb_GetHandle(void)
{
    return &uart_tx_lwrb;
}

