/**
 ******************************************************************************
 * @file           : uart_tx.c
 * @brief          : Source file for UART TX module.
 ******************************************************************************
 */

/* Includes ------------------------------------------------------------------*/
#include "uart_tx.h"
#include "usart.h"
#include "lwrb.h"
#include "uart_tx_queues.h"
#include "uart_tx_semaphores.h"
#include "uart_tx_tasks.h"


/* Private defines -----------------------------------------------------------*/

/* Private macros ------------------------------------------------------------*/

/* Private typedef -----------------------------------------------------------*/

/* Ring buffer for TX data */
lwrb_t uart_tx_Lwrb;
uint8_t uart_tx_buff_data[UART_TX_RING_BUFF_SIZE] = {0};


/* Private constants ---------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

/* Private function prototypes -----------------------------------------------*/

/* Private functions ---------------------------------------------------------*/

/* Exported functions --------------------------------------------------------*/
bool UartTx_Init(void)
{
    /* TODO: Initialize LwRB, Queue, and create UartTx_Task */

    /* Initialize ring buffer */
    if (lwrb_init(&uart_tx_Lwrb, uart_tx_buff_data, UART_TX_RING_BUFF_SIZE) == 0)
    {
    	return false;
    }

    /* Create the Queue */
	if (UartTxQueues_Init() == false)
	{
		return false;
	}


    /* Create the Semaphore */
	if (UartTxSemaphores_Init() == false)
	{
		return false;
	}


	/* Create the task */
	if (UartTxTasks_Init() == false)
	{
		return false;
	}

    return true;
}

bool UartTx_Send(const char *data, uint16_t len)
{
	QueueHandle_t txQueue = UartTxQueue_GetHandle();

	/* Validate input parameters and queue initialization state */
	if ((data == NULL) || (txQueue == NULL)  || (len == 0U) || (len > UART_TX_MAX_MSG_LEN))
	{
	    return false;
	}

	UartTx_QueueMsg_t queueMsg = {0};

	queueMsg.cmd = UART_TX_CMD_PRINT;

	queueMsg.len = len;

	memcpy ((void *)queueMsg.data, (const void *)data, len);

	BaseType_t sendResult = xQueueSend(txQueue, &queueMsg, portMAX_DELAY);

	if(sendResult == errQUEUE_FULL)
	{
		return false;
	}

    return true;
}

lwrb_t* UartTx_Lwrb_GetHandle(void)
{
	return &uart_tx_Lwrb;
}

