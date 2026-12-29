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
#include "uart_rx_semaphores.h"

/* Private defines -----------------------------------------------------------*/

/* Private macros ------------------------------------------------------------*/

/* Private typedef -----------------------------------------------------------*/

/* Private constants ---------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

/* Private function prototypes -----------------------------------------------*/

/* Private functions ---------------------------------------------------------*/

/* Exported functions --------------------------------------------------------*/

/**
 * @brief  Called in ISR context on USART3 DMA HT, TC, or UART IDLE line event.
 *         Releases the RX binary semaphore to wake UartRx_Task and requests a
 *         context switch if UartRx_Task has higher priority.
 * @param  huart: UART peripheral handle.
 * @param  Size:  Current DMA write index (unused directly; UartRx_Task reads
 *                the live hardware NDTR counter to coalesce back-to-back IRQs).
 */
void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t Size)
{
    (void)huart;
    (void)Size;

    /* TODO:
     * 1. Validate huart != NULL and huart->Instance == USART3.
     * 2. Fetch rx_sem = UartRx_Semaphore_GetHandle() and verify rx_sem != NULL.
     * 3. Call xSemaphoreGiveFromISR(rx_sem, &higher_prio_task_woken).
     * 4. Call portYIELD_FROM_ISR(higher_prio_task_woken).
     */
}

/**
 * @brief  Called in ISR context when a USART3 error (ORE, FE, NE, PE) occurs.
 *         Restarts Circular DMA RX so reception never stalls permanently.
 * @param  huart: UART peripheral handle.
 */
void HAL_UART_ErrorCallback(UART_HandleTypeDef *huart)
{
    (void)huart;

    /* TODO:
     * 1. Validate huart != NULL and huart->Instance == USART3.
     * 2. Call UartRx_StartDma() to clear error state, reset old_pos, and
     *    re-arm HAL_UARTEx_ReceiveToIdle_DMA().
     */
}
