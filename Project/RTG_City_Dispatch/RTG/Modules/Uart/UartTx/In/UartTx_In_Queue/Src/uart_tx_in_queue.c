/**
 ******************************************************************************
 * @file           : uart_tx_in_queue.c
 * @brief          : Source file for UART TX queues management.
 ******************************************************************************
 */

/* Includes ------------------------------------------------------------------*/
#include "uart_tx_in_queue.h"
#include <stddef.h>
#include "uart_tx_def.h"


/* Private defines -----------------------------------------------------------*/

/* Private macros ------------------------------------------------------------*/

/* Private typedef -----------------------------------------------------------*/

/* Private constants ---------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/
static QueueHandle_t uart_tx_queue = NULL;

/* Private function prototypes -----------------------------------------------*/

/* Private functions ---------------------------------------------------------*/

/* Exported functions --------------------------------------------------------*/

/**
 * @brief  Creates the FreeRTOS command queue holding UartTx_QueueMsg_t items
 *         passed by copy.
 * @retval true if allocated successfully, false on heap exhaustion.
 */
bool UartTx_InQueue_Init(void)
{
	static bool initialized = false;

    if (initialized != false)
    {
        return false;
    }

    uart_tx_queue = xQueueCreate(UART_TX_QUEUE_LEN, sizeof(UartTx_QueueMsg_t))    ;

    configASSERT(uart_tx_queue != NULL);


    if (uart_tx_queue == NULL)
    {
        return false;
    }

    initialized = true;
    return initialized;
}

/**
 * @brief  Returns the UART TX queue handle to producer and consumer modules.
 * @retval QueueHandle_t instance.
 */
QueueHandle_t UartTx_InQueue_GetHandle(void)
{
    return uart_tx_queue;
}
