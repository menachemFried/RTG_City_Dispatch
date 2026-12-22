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
#include <stdbool.h>
#include "FreeRTOS.h"
#include "semphr.h"

/* Exported defines ----------------------------------------------------------*/

/* Exported macros -----------------------------------------------------------*/

/* Exported types ------------------------------------------------------------*/

/* Exported constants --------------------------------------------------------*/

/* Exported variables --------------------------------------------------------*/

/* Exported functions prototypes ---------------------------------------------*/

/**
 * @brief  Allocates the binary semaphore used for DMA TX completion sync.
 * @retval true if created successfully, false otherwise.
 */
bool UartTx_Semaphore_Init(void);

/**
 * @brief  Returns the handle of the DMA TX completion binary semaphore.
 * @retval SemaphoreHandle_t instance, or NULL if uninitialized.
 */
SemaphoreHandle_t UartTx_Semaphore_GetHandle(void);

#ifdef __cplusplus
}
#endif

#endif /* UART_TX_SEMAPHORES_H_ */
