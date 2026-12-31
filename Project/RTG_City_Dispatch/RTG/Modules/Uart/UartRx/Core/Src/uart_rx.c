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
#include "task.h"
#include "uart_tx.h"
#include "cli_commands.h"
#include "uart_rx_out_queue.h"
#include "uart_rx_in_semaphore.h"
#include "uart_rx_task.h"
#include "uart_rx_cmd_task.h"

/* Private defines -----------------------------------------------------------*/

/* Private macros ------------------------------------------------------------*/

/* Private typedef -----------------------------------------------------------*/

/* Private constants ---------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

// The circular buffer that the DMA will write incoming UART data into.
// Declared as a correctly sized array as per the project requirements.
_Static_assert((UART_RX_DMA_BUFF_SIZE % 32U) == 0U, "UART_RX_DMA_BUFF_SIZE must be a multiple of 32 bytes");
uint8_t uart_rx_dma_buff[UART_RX_DMA_BUFF_SIZE] __attribute__((aligned(32))) = {0};

/* Tracks the last byte position read from the DMA circular buffer */
volatile size_t last_dma_read_pos = 0U;

/* Counts completed CLI commands dropped because the command queue was full */
static volatile uint32_t uart_rx_dropped_cmds = 0U;

/* Counts printable characters dropped because the command buffer was full */
static volatile uint32_t uart_rx_dropped_chars = 0U;

/* Private function prototypes -----------------------------------------------*/

/* Private functions ---------------------------------------------------------*/

/* Exported functions --------------------------------------------------------*/

/**
 * @brief  Initializes all UART RX module resources in dependency order:
 *         Binary Semaphore -> Command Queue -> CLI Commands -> Circular DMA RX
 *         -> Tasks (UartRx_Task + UartRx_ProcessCmdTask).
 * @retval true if initialization succeeded, false on any error or re-init.
 */
bool UartRx_Init(void)
{
    static bool initialized = false;

    if (initialized != false)
    {
        return false;
    }

    /* 1. Create the binary semaphore signaled by USART3 RX event ISR */
    if (UartRx_InSemaphore_Init() == false)
    {
        return false;
    }

    /* 2. Create the CLI command queue holding completed UartRx_QueueMsg_t lines */
    if (UartRx_OutQueue_Init() == false)
    {
        return false;
    }

    /* 3. Register CLI commands with FreeRTOS-Plus-CLI before tasks can call them */
    if (CLI_Commands_Init() == false)
    {
        return false;
    }

    /* 4. Start USART3 Circular DMA reception to IDLE */
    if (UartRx_StartDma() == false)
    {
        return false;
    }

    /* 5. Spawn UartRx_Task (Core) and UartRx_ProcessCmdTask (Out) last */
    if (UartRx_Task_Init() == false)
    {
        return false;
    }

    if (UartRx_CmdTask_Init() == false)
    {
        return false;
    }

    initialized = true;
    return initialized;
}

/**
 * @brief  Starts or restarts USART3 Circular DMA reception to IDLE and resets
 *         the tracked read position to 0.
 * @retval true if HAL_UARTEx_ReceiveToIdle_DMA() succeeded, false otherwise.
 */
bool UartRx_StartDma(void)
{
    /* Do not touch last_dma_read_pos while RX DMA is still active */
    if (huart3.RxState != HAL_UART_STATE_READY)
    {
        return false;
    }

    size_t prev_pos = last_dma_read_pos;
    last_dma_read_pos = 0U;

    HAL_StatusTypeDef status = HAL_UARTEx_ReceiveToIdle_DMA(&huart3, uart_rx_dma_buff, UART_RX_DMA_BUFF_SIZE);
    if (status != HAL_OK)
    {
        last_dma_read_pos = prev_pos;
        return false;
    }

    return true;
}

/**
 * @brief  Processes a slice of raw incoming UART bytes by passing each byte
 *         in order to UartRx_ProcessChar() with the shared wait deadline.
 * @param  data:               Pointer to the incoming byte slice (must not be NULL).
 * @param  len:                Number of bytes in `data` (ignored if 0).
 * @param  wait_deadline_tick: FreeRTOS tick deadline capping total queue-wait
 *                             time across this entire DMA wakeup.
 */
void UartRx_ProcessData(const uint8_t *data, uint16_t len, TickType_t wait_deadline_tick)
{
    /* Validate input pointer and byte count */
    if ((data == NULL) || (len == 0U) || (len > UART_RX_DMA_BUFF_SIZE))
    {
        return;
    }

    for (uint16_t i = 0U; i < len; ++i)
    {
    	UartRx_ProcessChar(data[i], wait_deadline_tick);
    }
}

/**
 * @brief  Processes a single incoming UART byte for the CLI line editor.
 *         Enqueues completed null-terminated command lines using the remaining
 *         time left in `wait_deadline_tick` (non-blocking once expired).
 * @param  chr:                Single incoming UART byte to process.
 * @param  wait_deadline_tick: FreeRTOS tick deadline capping total queue-wait
 *                             time across this entire DMA wakeup.
 */
void UartRx_ProcessChar(uint8_t chr, TickType_t wait_deadline_tick)
{
	static UartRx_QueueMsg_t queue_cmd_msg = {UART_RX_CMD_COMMAND, 0x0};

    QueueHandle_t rx_queue_handle = UartRx_OutQueue_GetHandle();

    /* Validate input parameters and queue initialization state */
    if (rx_queue_handle == NULL)
    {
        return;
    }


    if (chr == '\n')
    {
        /* Always null-terminate before sending to FreeRTOS-Plus-CLI */
        queue_cmd_msg.data[queue_cmd_msg.len] = '\0';

        if (queue_cmd_msg.len > 0U)
        {
            /* Compute remaining wait time from this wakeup's shared budget */
            TickType_t wait_ticks = 0U;
            int32_t remaining = (int32_t)(wait_deadline_tick - xTaskGetTickCount());
            if (remaining > 0)
            {
                wait_ticks = (TickType_t)remaining;
            }

            if (xQueueSend(rx_queue_handle, &queue_cmd_msg, wait_ticks) != pdPASS)
            {
                uart_rx_dropped_cmds++;
            }
        }

        /* Clear the input buffer ready to receive the next command */
        memset(queue_cmd_msg.data, 0x00, queue_cmd_msg.len);
        queue_cmd_msg.len = 0U;
    }
	else
	{
		if( chr == '\r' )
		{
			/* Ignore the character.  Newlines are used to
			 * detect the end of the input string. */
		}
        else if ((chr == '\b') || (chr == 0x7FU))
		{
			/* Backspace was pressed.  Erase the last character
			 * in the string - if any. */
			if( queue_cmd_msg.len > 0 )
			{
				queue_cmd_msg.len--;
				queue_cmd_msg.data[ queue_cmd_msg.len ] = '\0';
			}
		}
        else if (chr == '\t')
        {
            /* Expand Tab into four spaces while respecting buffer limit */
            for (uint8_t s = 0U; s < 4U; s++)
            {
                if (queue_cmd_msg.len < (UART_RX_MAX_CMD_LEN - 1U))
                {
                    queue_cmd_msg.data[queue_cmd_msg.len] = ' ';
                    queue_cmd_msg.len++;
                }
                else
                {
                    uart_rx_dropped_chars++;
                }
            }
        }
        else if (isprint((int)chr))
		{
			/* A character was entered.  Add it to the string
			 * entered so far.  When a \n is entered the complete
			 * string will be passed to the command interpreter. */
            if (queue_cmd_msg.len < (UART_RX_MAX_CMD_LEN - 1U))
            {
                queue_cmd_msg.data[queue_cmd_msg.len] = chr;
                queue_cmd_msg.len++;
            }
            else
            {
                uart_rx_dropped_chars++;
            }
		}
	}

}

/**
 * @brief  Returns the number of completed CLI commands dropped because the
 *         command queue remained full past the wakeup wait budget.
 * @retval Total dropped command count since boot.
 */
uint32_t UartRx_GetDroppedCmdCount(void)
{
    return uart_rx_dropped_cmds;
}

/**
 * @brief  Returns the number of printable characters dropped because the
 *         command line buffer reached UART_RX_MAX_CMD_LEN - 1.
 * @retval Total dropped character count since boot.
 */
uint32_t UartRx_GetDroppedCharCount(void)
{
    return uart_rx_dropped_chars;
}
