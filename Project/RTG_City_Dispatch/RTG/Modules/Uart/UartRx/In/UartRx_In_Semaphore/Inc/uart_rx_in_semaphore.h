/**
 ******************************************************************************
 * @file           : uart_rx_in_semaphore.h
 * @brief          : Header for uart_rx_in_semaphore.c file.
 ******************************************************************************
 */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef UART_RX_IN_SEMAPHORE_H_
#define UART_RX_IN_SEMAPHORE_H_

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
 * @brief  Creates the binary semaphore signaled by HAL_UARTEx_RxEventCallback()
 *         when new DMA RX data arrives.
 *         Note: xSemaphoreCreateBinary() initializes the semaphore in the
 *         empty (taken) state so UartRx_Task blocks until the first RX event.
 * @retval true if allocated successfully, false on allocation failure or re-init.
 */
bool UartRx_InSemaphore_Init(void);

/**
 * @brief  Returns the UART RX event binary semaphore handle.
 * @retval SemaphoreHandle_t instance, or NULL if not initialized.
 */
SemaphoreHandle_t UartRx_InSemaphore_GetHandle(void);

#ifdef __cplusplus
}
#endif

#endif /* UART_RX_IN_SEMAPHORE_H_ */
