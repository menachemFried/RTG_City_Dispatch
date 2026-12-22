/**
 ******************************************************************************
 * @file           : uart_tx_callback.h
 * @brief          : Header for uart_tx_callback.c file.
 ******************************************************************************
 */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef UART_TX_CALLBACK_H_
#define UART_TX_CALLBACK_H_

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "usart.h"

/* Exported defines ----------------------------------------------------------*/

/* Exported macros -----------------------------------------------------------*/

/* Exported types ------------------------------------------------------------*/

/* Exported constants --------------------------------------------------------*/

/* Exported variables --------------------------------------------------------*/

/* Exported functions prototypes ---------------------------------------------*/

/**
 * @brief  HAL UART TX complete interrupt callback (overrides __weak HAL symbol).
 * @param  huart: Pointer to the UART handle that finished transmitting.
 */
void HAL_UART_TxCpltCallback(UART_HandleTypeDef *huart);

#ifdef __cplusplus
}
#endif

#endif /* UART_TX_CALLBACK_H_ */
