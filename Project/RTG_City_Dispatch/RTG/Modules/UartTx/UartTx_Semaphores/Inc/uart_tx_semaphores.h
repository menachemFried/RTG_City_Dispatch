/**
 ******************************************************************************
 * @file           : uart_tx_semaphores.h
 * @brief          : Header for uart_tx_semaphores.c file.
 ******************************************************************************
 */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef UART_TX_SEMAPHORES_H_
#define UART_TX_SEMAPHORES_H_

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "FreeRTOS.h"
#include "semphr.h"
#include "uart_tx_def.h"

/* Exported defines ----------------------------------------------------------*/

/* Exported macros -----------------------------------------------------------*/

/* Exported types ------------------------------------------------------------*/

/* Exported constants --------------------------------------------------------*/

/* Exported variables --------------------------------------------------------*/

/* Exported functions prototypes ---------------------------------------------*/
bool UartTxSemaphores_Init(void);
SemaphoreHandle_t UartTxSemaphore_GetHandle(void);

#ifdef __cplusplus
}
#endif

#endif /* UART_TX_SEMAPHORES_H_ */
