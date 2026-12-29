/**
 ******************************************************************************
 * @file           : uart_rx_semaphores.h
 * @brief          : Header for uart_rx_semaphores.c file.
 ******************************************************************************
 */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef UART_RX_SEMAPHORES_H_
#define UART_RX_SEMAPHORES_H_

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
 * @brief  Allocates the binary semaphore used to signal UartRx_Task from
 *         HAL_UARTEx_RxEventCallback() when new DMA RX data arrives.
 * @retval true if created successfully, false otherwise.
 */
bool UartRx_Semaphore_Init(void);

/**
 * @brief  Returns the handle of the UART RX event binary semaphore.
 * @retval SemaphoreHandle_t instance, or NULL if uninitialized.
 */
SemaphoreHandle_t UartRx_Semaphore_GetHandle(void);

#ifdef __cplusplus
}
#endif

#endif /* UART_RX_SEMAPHORES_H_ */
