/**
 ******************************************************************************
 * @file           : uart_rx.c
 * @brief          : Main entry point, Circular DMA buffer extraction, and
 *                   FreeRTOS-Plus-CLI line processing for the UART RX module.
 *
 * ============================================================================
 *                      UART RX MODULE ARCHITECTURE OVERVIEW
 * ============================================================================
 * This module provides asynchronous, interrupt-driven UART reception over
 * USART3 Circular DMA (DMA1_Stream1) integrated with FreeRTOS-Plus-CLI:
 *
 *   [USART3 Hardware RX Pin]
 *              |
 *              v  (Circular DMA1_Stream1 - zero CPU overhead)
 *   [Circular DMA RX Buffer (512B, 32-byte aligned)]
 *              |
 *              |  (HAL_UARTEx_RxEventCallback on HT / TC / IDLE
 *              |   gives RX binary semaphore from ISR - zero memcpy in ISR)
 *              v
 *   [UartRx_Task] ---> [UartRx_ProcessDmaBuffer()]
 *                            |  1. Read live DMA pos via __HAL_DMA_GET_COUNTER()
 *                            |  2. SCB_InvalidateDCache_by_Addr()
 *                            |  3. Extract slice(s) from old_pos..pos (wrap-around)
 *                            v
 *                      [UartRx_ProcessData()] ---> [UartRx_ProcessChar()]
 *                            |  Line editor: isprint() + Echo, BS/DEL, Ctrl+C
 *                            |  On Enter: xQueueSend(cmd_queue, cmd_buf, 0)
 *                            v  (non-blocking push - DMA RX never stalls)
 *                 [CLI Command Queue (8 x 128B)]
 *                            |
 *                            v
 *                 [UartRx_ProcessCmdTask] (lower priority)
 *                            |  FreeRTOS_CLIProcessCommand() loop
 *                            v
 *                      [UartTx_Send()] ---> (Async DMA TX output)
 *
 * Key Design Points:
 * 1. Hardware Circular DMA as Ring Buffer (No Extra Queue Needed):
 *    DMA writes continuously into the circular buffer while updating NDTR.
 *    The ISR only releases the binary semaphore (no memcpy in ISR), and
 *    UartRx_Task reads all accumulated bytes up to the current NDTR position.
 *
 * 2. Cortex-M7 D-Cache Coherency:
 *    Because the DMA buffer resides in cacheable SRAM1 on STM32F7, it MUST be
 *    32-byte aligned with a size multiple of 32 bytes. Before reading new bytes,
 *    UartRx_ProcessDmaBuffer() invalidates the D-Cache lines covering the
 *    buffer so the CPU always reads fresh data written by DMA.
 *
 * 3. Error Recovery:
 *    If a UART RX error (Overrun, Framing, Noise) occurs, HAL aborts RX DMA.
 *    HAL_UART_ErrorCallback() calls UartRx_StartDma() to reset old_pos and
 *    re-arm circular reception automatically.
 ******************************************************************************
 */

/* Includes ------------------------------------------------------------------*/
#include <ctype.h>
#include <stddef.h>
#include <string.h>

#include "uart_rx.h"

#include "usart.h"
#include "FreeRTOS.h"
#include "queue.h"
#include "uart_tx.h"
#include "cli_commands.h"
#include "uart_rx_queues.h"
#include "uart_rx_semaphores.h"
#include "uart_rx_tasks.h"

/* Private defines -----------------------------------------------------------*/

/* Private macros ------------------------------------------------------------*/

/* Private typedef -----------------------------------------------------------*/

/* Private constants ---------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

// The circular buffer that the DMA will write incoming UART data into.
// Declared as a correctly sized array as per the project requirements.
uint8_t uart_rx_dma_buff[UART_RX_DMA_BUFF_SIZE] __attribute__((aligned(32))) = {0};

/* Private function prototypes -----------------------------------------------*/

/* Private functions ---------------------------------------------------------*/

/* Exported functions --------------------------------------------------------*/

/**
 * @brief  Initializes all UART RX module resources in dependency order:
 *         Binary Semaphore -> Command Queue -> CLI Commands -> Circular DMA
 *         -> Tasks (UartRx_Task + UartRx_ProcessCmdTask).
 * @retval true if initialization succeeded, false on any error or re-init.
 */
bool UartRx_Init(void)
{
    /* TODO:
     * 1. Guard against double initialization (static bool initialized).
     * 2. Call UartRx_Semaphore_Init().
     * 3. Call UartRx_Queue_Init() to create the CLI command queue.
     * 4. Call CLI_Commands_Init() to register CLI commands.
     * 5. Call UartRx_StartDma() to begin circular DMA reception.
     * 6. Call UartRx_Task_Init() to spawn UartRx_Task and UartRx_ProcessCmdTask.
     * 7. Mark initialized = true and return true.
     */

	static bool initialized = false;

    if (initialized != false)
    {
        return false;
    }


    /* Create the FreeRTOS command queue that buffers incoming print requests */
    if (UartRx_Queue_Init() == false)
    {
        return false;
    }

    /* Create the binary semaphore signaled by DMA RX complete ISR */
    if (UartRx_Semaphore_Init() == false)
    {
        return false;
    }

    /* Spawn the gate-keeper task that drains the queue and drives UART TX DMA */
    if (UartRx_Task_Init() == false)
    {
        return false;
    }


    if (CLI_Commands_Init() == false)
    {
        return false;
    }


    if (UartRx_StartDma() == false)
    {
        return false;
    }

    initialized = true;
    return initialized;
}

/**
 * @brief  Starts or restarts USART3 Circular DMA reception to IDLE and resets
 *         the tracked read index (`uart_rx_old_pos`) to 0.
 * @retval true if HAL_UARTEx_ReceiveToIdle_DMA() succeeded, false otherwise.
 */
bool UartRx_StartDma(void)
{
    /* TODO:
     * 1. Reset uart_rx_old_pos = 0U.
     * 2. Start HAL_UARTEx_ReceiveToIdle_DMA(&huart3, uart_rx_dma_buf, UART_RX_DMA_BUFF_SIZE).
     * 3. Return (status == HAL_OK).
     */
	HAL_StatusTypeDef status = HAL_UARTEx_ReceiveToIdle_DMA(&huart3, uart_rx_dma_buff, UART_RX_DMA_BUFF_SIZE);
	return (status == HAL_OK);
}

/**
 * @brief  Feeds a slice of raw incoming bytes one byte at a time into
 *         UartRx_ProcessChar().
 * @param  data: Pointer to incoming bytes (must not be NULL).
 * @param  len:  Number of bytes to process.
 */
void UartRx_ProcessData(const uint8_t *data, uint16_t len)
{
    (void)data;
    (void)len;

    /* TODO:
     * 1. Validate arguments: if ((data == NULL) || (len == 0U)) return.
     * 2. Loop through each byte and call UartRx_ProcessChar(data[i]).
     */

    /* Validate input parameters and queue initialization state */
    if ((data == NULL) || (len == 0U) || (len > (UART_RX_DMA_BUFF_SIZE)))
    {
        return;
    }

    for (int i = 0; i < len; ++i)
    {
    	UartRx_ProcessChar(data[i]);
	}

}

/**
 * @brief  Handles a single incoming UART byte for the CLI line editor.
 *         Enqueues completed lines non-blocking into the CLI command queue
 *         for asynchronous execution by UartRx_ProcessCmdTask.
 * @param  chr: Single incoming byte from the UART RX stream.
 */
void UartRx_ProcessChar(uint8_t chr)
{
	static UartRx_QueueMsg_t queue_cmd_msg = {UART_RX_CMD_COMMAND, 0x0};


    (void)chr;


    QueueHandle_t rx_queue = UartRx_Queue_GetHandle();

    /* Validate input parameters and queue initialization state */
    if (rx_queue == NULL)
    {
        return;
    }


	if( chr == '\n' )
	{

		xQueueSend(rx_queue, &queue_cmd_msg, portMAX_DELAY);

		/* All the strings generated by the command processing
		 * have been sent.  Clear the input string ready to receive
		 * the next command. */
		memset( queue_cmd_msg.data, 0x00, queue_cmd_msg.len );
		queue_cmd_msg.len = 0;

	}
	else
	{
		if( chr == '\r' )
		{
			/* Ignore the character.  Newlines are used to
			 * detect the end of the input string. */
		}
		else if( chr == '\b' )
		{
			/* Backspace was pressed.  Erase the last character
			 * in the string - if any. */
			if( queue_cmd_msg.len > 0 )
			{
				queue_cmd_msg.len--;
				queue_cmd_msg.data[ queue_cmd_msg.len ] = '\0';
			}
		}
		else
		{
			/* A character was entered.  Add it to the string
			 * entered so far.  When a \n is entered the complete
			 * string will be passed to the command interpreter. */
			if( queue_cmd_msg.len < UART_RX_MAX_MSG_LEN )
			{
				queue_cmd_msg.data[ queue_cmd_msg.len ] = chr;
				queue_cmd_msg.len++;
			}
		}
	}

}



