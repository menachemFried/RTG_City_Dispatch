/**
 ******************************************************************************
 * @file           : uart_tx_callback.c
 * @brief          : UART TX interrupt callbacks implementation.
 ******************************************************************************
 */

/* Includes ------------------------------------------------------------------*/
#include "uart_tx_callback.h"
#include "FreeRTOS.h"
#include "semphr.h"
#include "uart_tx_out_semaphore.h"

/* Private defines -----------------------------------------------------------*/

/* Private macros ------------------------------------------------------------*/

/* Private typedef -----------------------------------------------------------*/

/* Private constants ---------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

/* Private function prototypes -----------------------------------------------*/

/* Private functions ---------------------------------------------------------*/

/* Exported functions --------------------------------------------------------*/

/**
 * @brief  Called in ISR context when USART3 finishes sending the active DMA block.
 *         Releases the binary semaphore to wake UartTx_Task and triggers an
 *         immediate context switch if UartTx_Task has higher priority.
 * @param  huart: UART peripheral handle.
 */
void HAL_UART_TxCpltCallback(UART_HandleTypeDef *huart)
{
    if (huart == NULL)
    {
        return;
    }

    if (huart->Instance == USART3)
    {
        SemaphoreHandle_t tx_sem_handle = UartTx_OutSemaphore_GetHandle();
        if (tx_sem_handle != NULL)
        {
            BaseType_t higher_prio_task_woken = pdFALSE;
            xSemaphoreGiveFromISR(tx_sem_handle, &higher_prio_task_woken);
            portYIELD_FROM_ISR(higher_prio_task_woken);
        }
    }
}
