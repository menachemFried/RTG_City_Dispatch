/**
 ******************************************************************************
 * @file           : uart_tx_in_queue.h
 * @brief          : Header for uart_tx_in_queue.c file.
 ******************************************************************************
 */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef UART_TX_IN_QUEUE_H_
#define UART_TX_IN_QUEUE_H_

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include <stdbool.h>
#include "FreeRTOS.h"
#include "queue.h"


/* Exported defines ----------------------------------------------------------*/

/* Exported macros -----------------------------------------------------------*/

/* Exported types ------------------------------------------------------------*/

/* Exported constants --------------------------------------------------------*/

/* Exported variables --------------------------------------------------------*/

/* Exported functions prototypes ---------------------------------------------*/

/**
 * @brief  Allocates the FreeRTOS command queue for UART TX messages.
 * @retval true if queue creation succeeded, false otherwise.
 */
bool UartTx_InQueue_Init(void);

/**
 * @brief  Returns the handle of the UART TX command queue.
 * @retval QueueHandle_t of the TX queue, or NULL if uninitialized.
 */
QueueHandle_t UartTx_InQueue_GetHandle(void);

#ifdef __cplusplus
}
#endif

#endif /* UART_TX_IN_QUEUE_H_ */
