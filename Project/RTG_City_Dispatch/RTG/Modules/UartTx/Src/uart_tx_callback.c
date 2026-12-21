/**
 ******************************************************************************
 * @file           : uart_tx_callback.c
 * @brief          : UART TX interrupt callbacks implementation.
 ******************************************************************************
 */

/* Includes ------------------------------------------------------------------*/
#include "uart_tx_callback.h"

#include "FreeRTOS.h"
#include "uart_tx_semaphores.h"

/* Private defines -----------------------------------------------------------*/

/* Private macros ------------------------------------------------------------*/

/* Private typedef -----------------------------------------------------------*/

/* Private constants ---------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

/* Private function prototypes -----------------------------------------------*/

/* Private functions ---------------------------------------------------------*/

/* Exported functions --------------------------------------------------------*/
void HAL_UART_TxCpltCallback(UART_HandleTypeDef *huart)
{

	portBASE_TYPE xHigherPriorityTaskWoken_give = pdFAIL;

    if (huart->Instance == USART3)
    {
    	xSemaphoreGiveFromISR(UartTxSemaphore_GetHandle(), &xHigherPriorityTaskWoken_give);

    	portYIELD_FROM_ISR(xHigherPriorityTaskWoken_give);
    }



}
