/**
 ******************************************************************************
 * @file           : uart_tx_task.c
 * @brief          : Source file for UART TX tasks.
 ******************************************************************************
 */

/* Includes ------------------------------------------------------------------*/
#include "uart_tx_task.h"

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "usart.h"
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include "semphr.h"
#include "lwrb.h"
#include "uart_tx_def.h"
#include "uart_tx.h"
#include "uart_tx_in_queue.h"
#include "uart_tx_out_semaphore.h"


/* External variables --------------------------------------------------------*/

/* Private defines -----------------------------------------------------------*/

/* Private macros ------------------------------------------------------------*/

/* Private typedef -----------------------------------------------------------*/

/* Private constants ---------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

/* Private function prototypes -----------------------------------------------*/

/* Private functions ---------------------------------------------------------*/

/* Exported functions --------------------------------------------------------*/

/**
 * @brief  Creates the UART TX gatekeeper task that exclusively owns LwRB
 *         and USART3 TX DMA operations.
 * @retval true if xTaskCreate returned pdPASS, false otherwise.
 */
bool UartTx_Task_Init(void)
{
	static bool initialized = false;

    if (initialized != false)
    {
        return false;
    }

    BaseType_t task_created = xTaskCreate(
        UartTx_Task,
        UART_TX_TASK_NAME,
        UART_TX_TASK_STACK_WORDS,
        NULL,
        UART_TX_TASK_PRIORITY,
        NULL);

    configASSERT(task_created == pdPASS);

    if (task_created != pdPASS)
    {
        return false;
    }

    initialized = true;
    return initialized;
}

/**
 * @brief  UART TX gatekeeper loop.
 *         1. Sleeps on the command queue when both queue and LwRB are empty.
 *         2. Drains queued messages into LwRB while space permits (coalescing).
 *         3. Cleans Cortex-M7 D-Cache and transmits the next contiguous linear
 *            block from LwRB over USART3 Normal DMA, sleeping until ISR signals
 *            completion via the binary semaphore.
 * @param  argument: Unused task parameter.
 */
void UartTx_Task(void *argument)
{
    (void)argument;

    /* Validate required handles once at task startup */
    QueueHandle_t     tx_queue_handle = UartTx_InQueue_GetHandle();
    SemaphoreHandle_t tx_sem_handle   = UartTx_OutSemaphore_GetHandle();
    lwrb_t           *tx_lwrb_handle  = UartTx_Lwrb_GetHandle();

    if ((tx_queue_handle == NULL) || (tx_sem_handle == NULL) || (tx_lwrb_handle == NULL))
    {
        vTaskDelete(NULL);
        return;
    }



    lwrb_sz_t         lwrb_free_space    = 0U;
    uint8_t          *dma_send_ptr       = NULL;
    lwrb_sz_t         dma_send_size      = 0U;
    UartTx_QueueMsg_t read_queue_msg     = {0};
    bool              stop_queue_reading = false;


    while(1)
    {

    	/* Step 1: Sleep on the queue (0% CPU) only when both Queue and LwRB have no data */
    	dma_send_size = lwrb_get_linear_block_read_length(tx_lwrb_handle);

    	if((uxQueueMessagesWaiting(tx_queue_handle) == 0) && ((dma_send_size == 0)))
    	{
    		/* Peek blocks until an item arrives without removing it from the queue */
    		xQueuePeek(tx_queue_handle, &read_queue_msg, portMAX_DELAY);
    	}

		/* Step 2: Drain pending messages from the queue into the LwRB circular buffer */
		while((uxQueueMessagesWaiting(tx_queue_handle) > 0) && (stop_queue_reading == false) )
		{
			/* Inspect front message without popping yet in case LwRB lacks free space */
			xQueuePeek( tx_queue_handle, &read_queue_msg, pdMS_TO_TICKS(UART_TX_QUEUE_WAIT_MS));

			switch (read_queue_msg.cmd)
			{
				case UART_TX_CMD_PRINT:

					lwrb_free_space = lwrb_get_free(tx_lwrb_handle);

					if(lwrb_free_space >= read_queue_msg.len)
					{
						/* Enough room in LwRB: pop message from queue and append payload */
						xQueueReceive(tx_queue_handle, &read_queue_msg, pdMS_TO_TICKS(UART_TX_QUEUE_WAIT_MS) );

						lwrb_write(tx_lwrb_handle, read_queue_msg.data, read_queue_msg.len);

					}
					else
					{
						/* LwRB is full: leave message in queue and flush current LwRB via DMA first */
						stop_queue_reading = true;
					}

					break;
				case UART_TX_CMD_FLUSH:
					/* Placeholder: consume command until FLUSH barrier behavior is implemented */
					xQueueReceive( tx_queue_handle, &read_queue_msg, pdMS_TO_TICKS(UART_TX_QUEUE_WAIT_MS) );

					break;
				case UART_TX_CMD_RESET:
					/* Placeholder: consume command until RESET buffer behavior is implemented */
					xQueueReceive( tx_queue_handle, &read_queue_msg, pdMS_TO_TICKS(UART_TX_QUEUE_WAIT_MS) );

					break;
				default:
					/* Discard unrecognized command ID to prevent stalling the queue */
					xQueueReceive( tx_queue_handle, &read_queue_msg, pdMS_TO_TICKS(UART_TX_QUEUE_WAIT_MS) );

					stop_queue_reading = true;
					break;
			}

		}

		/* Step 3: Zero-copy linear block DMA transfer from LwRB to USART3 */
    	dma_send_size = lwrb_get_linear_block_read_length(tx_lwrb_handle);

		if(dma_send_size > 0)
		{
			dma_send_ptr = lwrb_get_linear_block_read_address(tx_lwrb_handle);

			dma_send_size = (dma_send_size > (lwrb_sz_t)UINT16_MAX) ? (lwrb_sz_t)UINT16_MAX : dma_send_size;

			if (dma_send_ptr != NULL)
			{
				/* Clean D-Cache lines covering the DMA TX buffer (32-byte aligned for Cortex-M7) */
				uintptr_t aligned_addr = (uintptr_t)dma_send_ptr & ~(uintptr_t)0x1FU;
				int32_t   aligned_size = (int32_t)(dma_send_size + ((uintptr_t)dma_send_ptr - aligned_addr));
				SCB_CleanDCache_by_Addr((uint32_t *)aligned_addr, aligned_size);

				/* Kick off non-blocking Normal-mode DMA transfer */
				if(HAL_UART_Transmit_DMA(&huart3, dma_send_ptr, dma_send_size) == HAL_OK)
				{
					/* Bound wait above a full 4096B transfer @ 921600 baud (~45 ms) so a TX DMA error never deadlocks */
					if (xSemaphoreTake(tx_sem_handle, pdMS_TO_TICKS(100U)) == pdTRUE)
					{
						/* Advance LwRB read pointer past the bytes that were just transmitted */
						lwrb_skip(tx_lwrb_handle, dma_send_size); /* Data sent, ignore these */
					}
					else
					{
						/* Reset stuck TX state so the next loop iteration can recover cleanly */
						(void)HAL_UART_AbortTransmit(&huart3);
					}
				}
				else
				{
					/* Back off briefly so UartTx_Task does not spin at 100% CPU if DMA is busy/errored */
					vTaskDelay(pdMS_TO_TICKS(1U));
				}
			}
		}

		/* Reset per-iteration local state before next cycle */
	    lwrb_free_space    = 0U;
	    dma_send_ptr       = NULL;
	    dma_send_size      = 0;
	    memset((void*)&read_queue_msg,0,sizeof(read_queue_msg));
	    stop_queue_reading = false;

    }


    vTaskDelete(NULL);
}
