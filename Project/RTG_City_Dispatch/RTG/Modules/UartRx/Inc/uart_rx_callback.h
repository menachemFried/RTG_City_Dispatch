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
 * @brief  HAL UART RX event interrupt callback (overrides __weak HAL symbol).
 *         Invoked on DMA Half-Transfer (HT), Transfer-Complete (TC), or UART
 *         IDLE line detection when using HAL_UARTEx_ReceiveToIdle_DMA().
 * @param  huart: Pointer to the UART handle that generated the RX event.
 * @param  Size:  Current DMA write position in the circular RX buffer.
 */
void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t Size);

/**
 * @brief  HAL UART error interrupt callback (overrides __weak HAL symbol).
 *         Invoked on RX errors (Overrun, Framing, Noise, Parity) so the module
 *         can recover and restart Circular DMA reception.
 * @param  huart: Pointer to the UART handle that encountered an error.
 */
void HAL_UART_ErrorCallback(UART_HandleTypeDef *huart);

#ifdef __cplusplus
}
#endif

#endif /* UART_RX_CALLBACK_H_ */
