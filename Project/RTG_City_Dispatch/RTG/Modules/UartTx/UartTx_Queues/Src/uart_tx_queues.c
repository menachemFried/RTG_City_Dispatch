/**
 ******************************************************************************
 * @file           : uart_tx_queues.c
 * @brief          : Source file for UART TX queues management.
 ******************************************************************************
 */

/* Includes ------------------------------------------------------------------*/
#include "uart_tx_queues.h"

static QueueHandle_t UartTxQueue = NULL;

/* Private defines -----------------------------------------------------------*/

/* Private macros ------------------------------------------------------------*/

/* Private typedef -----------------------------------------------------------*/

/* Private constants ---------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

/* Private function prototypes -----------------------------------------------*/

/* Private functions ---------------------------------------------------------*/

/* Exported functions --------------------------------------------------------*/
bool UartTxQueues_Init(void)
{
	UartTxQueue =  xQueueCreate(UART_TX_QUEUE_LEN, sizeof(UartTx_QueueMsg_t));

	if(UartTxQueue == NULL)
	{
		return false;
	}

	return true;
}

QueueHandle_t UartTxQueue_GetHandle(void)
{
    return UartTxQueue;
}
