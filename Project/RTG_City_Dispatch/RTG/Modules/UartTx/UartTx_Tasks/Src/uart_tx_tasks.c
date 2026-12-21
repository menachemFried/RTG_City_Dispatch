/**
 ******************************************************************************
 * @file           : uart_tx_tasks.c
 * @brief          : Source file for UART TX tasks.
 ******************************************************************************
 */

/* Includes ------------------------------------------------------------------*/

#include <string.h>

#include "uart_tx_tasks.h"

#include "main.h"

#include "uart_tx.h"
#include "uart_tx_queues.h"
#include "uart_tx_semaphores.h"

#include "lwrb.h"


/* External variables --------------------------------------------------------*/

extern UART_HandleTypeDef huart3;
extern DMA_HandleTypeDef hdma_usart3_tx;

/* Private defines -----------------------------------------------------------*/

/* Private macros ------------------------------------------------------------*/

/* Private typedef -----------------------------------------------------------*/

/* Private constants ---------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

/* Private function prototypes -----------------------------------------------*/

/* Private functions ---------------------------------------------------------*/

/* Exported functions --------------------------------------------------------*/
bool UartTxTasks_Init(void)
{
	BaseType_t xReturned = pdFAIL;

	/* Create the task at priority 1... */
	xReturned = xTaskCreate(UartTx_Task,
			"Uart Tx Task",
			1000,
			NULL,
			1,
			NULL);
	configASSERT(xReturned == pdPASS);

	if (xReturned != pdPASS)
	{
		return false;
	}

    return true;
}

void UartTx_Task(void *argument)
{
    /* TODO: Implement UART TX gatekeeper loop (Queue -> LwRB -> DMA / Sleep) */
    (void)argument;

    uint32_t uart_tx_Lwrb_free_space = 0;
    uint8_t* uart_tx_pDMA_send_start = 0;
    size_t   uart_tx_DMA_send_size = 0;
    UartTx_QueueMsg_t uart_tx_read_queueMsg = {0};
    bool stop_queueMSG_reading = false;


    while(1)
    {

    	uart_tx_DMA_send_size = lwrb_get_linear_block_read_length(UartTx_Lwrb_GetHandle());

    	if((uxQueueMessagesWaiting(UartTxQueue_GetHandle()) == 0) && ((uart_tx_DMA_send_size == 0)))
    	{
    		xQueuePeek( UartTxQueue_GetHandle(), &uart_tx_read_queueMsg, portMAX_DELAY);
    	}

		while((uxQueueMessagesWaiting(UartTxQueue_GetHandle()) > 0) && (stop_queueMSG_reading == false) )
		{
			xQueuePeek( UartTxQueue_GetHandle(), &uart_tx_read_queueMsg, 50);

			switch (uart_tx_read_queueMsg.cmd)
			{
				case UART_TX_CMD_PRINT:

					uart_tx_Lwrb_free_space = lwrb_get_free(UartTx_Lwrb_GetHandle());

					if(uart_tx_Lwrb_free_space > uart_tx_read_queueMsg.len)
					{

						xQueueReceive( UartTxQueue_GetHandle(), &uart_tx_read_queueMsg, 50);

						lwrb_write(UartTx_Lwrb_GetHandle(), uart_tx_read_queueMsg.data, uart_tx_read_queueMsg.len);

					}
					else
					{
						stop_queueMSG_reading = true;
					}

					break;
				case UART_TX_CMD_FLUSH:
					xQueueReceive( UartTxQueue_GetHandle(), &uart_tx_read_queueMsg, 50);

					break;
				case UART_TX_CMD_RESET:
					xQueueReceive( UartTxQueue_GetHandle(), &uart_tx_read_queueMsg, 50);

					break;
				default:
					xQueueReceive( UartTxQueue_GetHandle(), &uart_tx_read_queueMsg, 50);

					stop_queueMSG_reading = true;
					break;
			}

		}

		uart_tx_DMA_send_size = lwrb_get_linear_block_read_length(UartTx_Lwrb_GetHandle());

		if(uart_tx_DMA_send_size > 0)
		{
			uart_tx_pDMA_send_start = lwrb_get_linear_block_read_address(UartTx_Lwrb_GetHandle());

			/* Clean D-Cache lines covering the DMA TX buffer (32-byte aligned for Cortex-M7) */
			uintptr_t aligned_addr = (uintptr_t)uart_tx_pDMA_send_start & ~(uintptr_t)0x1FU;
			int32_t   aligned_size = (int32_t)(uart_tx_DMA_send_size + ((uintptr_t)uart_tx_pDMA_send_start - aligned_addr));
			SCB_CleanDCache_by_Addr((uint32_t *)aligned_addr, aligned_size);

			HAL_UART_Transmit_DMA(&huart3, uart_tx_pDMA_send_start, uart_tx_DMA_send_size);

			// Wait for the semaphore that indicates transmission is done.
			xSemaphoreTake(UartTxSemaphore_GetHandle(), portMAX_DELAY);

	        lwrb_skip(UartTx_Lwrb_GetHandle(), uart_tx_DMA_send_size);/* Data sent, ignore these */
		}

		// reset variable data
	    uart_tx_Lwrb_free_space = 0;
	    uart_tx_pDMA_send_start = 0;
	    uart_tx_DMA_send_size = 0;
	    memset((void*)&uart_tx_read_queueMsg,0,sizeof(uart_tx_read_queueMsg));
	    stop_queueMSG_reading = false;

    }



    vTaskDelete(NULL);
}
