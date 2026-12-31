/**
 ******************************************************************************
 * @file           : uart_rx_callback.c
 * @brief          : UART RX interrupt callbacks implementation.
 ******************************************************************************
 */

/* Includes ------------------------------------------------------------------*/
#include "uart_rx_callback.h"
#include <stddef.h>
#include "FreeRTOS.h"
#include "semphr.h"
#include "uart_rx.h"
#include "uart_rx_in_semaphore.h"

/* Private defines -----------------------------------------------------------*/

/* Private macros ------------------------------------------------------------*/

/* Private typedef -----------------------------------------------------------*/

/* Private constants ---------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

/* Private function prototypes -----------------------------------------------*/

/* Private functions ---------------------------------------------------------*/

/* Exported functions --------------------------------------------------------*/

/**
 * @brief  Called in ISR context on USART3 DMA HT, TC, or UART IDLE line event
 *         (overrides __weak HAL symbol). Releases the RX binary semaphore to
 *         wake UartRx_Task and requests a context switch if needed.
 * @param  huart: Pointer to the UART handle that generated the RX event.
 * @param  Size:  Current DMA write index (unused directly; UartRx_Task reads
 *                the live hardware NDTR counter to coalesce back-to-back IRQs).
 */
void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t Size)
{
    (void)Size;

    /* Filter events to USART3 only */
    if ((huart == NULL) || (huart->Instance != USART3))
    {
        return;
    }

    SemaphoreHandle_t rx_sem_handle = UartRx_InSemaphore_GetHandle();
    if (rx_sem_handle == NULL)
    {
        return;
    }

    /* Wake UartRx_Task from ISR without copying data here */
    BaseType_t higher_prio_task_woken = pdFALSE;
    xSemaphoreGiveFromISR(rx_sem_handle, &higher_prio_task_woken);
    portYIELD_FROM_ISR(higher_prio_task_woken);
}

/**
 * @brief  Called in ISR context when a USART3 error (ORE, FE, NE, PE) occurs
 *         (overrides __weak HAL symbol). Restarts Circular DMA RX so reception
 *         never stalls permanently.
 * @param  huart: Pointer to the UART handle that encountered an error.
 */
void HAL_UART_ErrorCallback(UART_HandleTypeDef *huart)
{
    /* Filter error events to USART3 only */
    if ((huart == NULL) || (huart->Instance != USART3))
    {
        return;
    }

    /* Re-arm Circular DMA RX only if HAL actually aborted RX reception */
    if (huart->RxState == HAL_UART_STATE_READY)
    {
        (void)UartRx_StartDma();
    }
}
