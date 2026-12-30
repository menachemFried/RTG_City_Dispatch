/**
 ******************************************************************************
 * @file           : uart_rx_callback.h
 * @brief          : Header for uart_rx_callback.c file.
 ******************************************************************************
 */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef UART_RX_CALLBACK_H_
#define UART_RX_CALLBACK_H_

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include <stdint.h>
#include "usart.h"

/* Exported defines ----------------------------------------------------------*/

/* Exported macros -----------------------------------------------------------*/

/* Exported types ------------------------------------------------------------*/

/* Exported constants --------------------------------------------------------*/

/* Exported variables --------------------------------------------------------*/

/* Exported functions prototypes ---------------------------------------------*/

/**
 * @brief  Called in ISR context on USART3 DMA HT, TC, or UART IDLE line event
 *         (overrides __weak HAL symbol). Releases the RX binary semaphore to
 *         wake UartRx_Task and requests a context switch if needed.
 * @param  huart: Pointer to the UART handle that generated the RX event.
 * @param  Size:  Current DMA write index (unused directly; UartRx_Task reads
 *                the live hardware NDTR counter to coalesce back-to-back IRQs).
 */
void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t Size);

/**
 * @brief  Called in ISR context when a USART3 error (ORE, FE, NE, PE) occurs
 *         (overrides __weak HAL symbol). Restarts Circular DMA RX so reception
 *         never stalls permanently.
 * @param  huart: Pointer to the UART handle that encountered an error.
 */
void HAL_UART_ErrorCallback(UART_HandleTypeDef *huart);

#ifdef __cplusplus
}
#endif

#endif /* UART_RX_CALLBACK_H_ */
