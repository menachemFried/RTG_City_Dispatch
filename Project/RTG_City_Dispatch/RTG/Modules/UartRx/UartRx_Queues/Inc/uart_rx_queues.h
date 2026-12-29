/**
 ******************************************************************************
 * @file           : uart_rx_queues.h
 * @brief          : Header for uart_rx_queues.c file.
 ******************************************************************************
 */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef UART_RX_QUEUES_H_
#define UART_RX_QUEUES_H_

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
 * @brief  Allocates the FreeRTOS queue that carries completed CLI command
 *         strings (char[UART_RX_MAX_CMD_LEN]) from producers (e.g. UartRx_Task)
 *         to UartRx_ProcessCmdTask.
 * @retval true if queue creation succeeded, false otherwise.
 */
bool UartRx_Queue_Init(void);

/**
 * @brief  Returns the handle of the CLI command queue.
 * @retval QueueHandle_t of the command queue, or NULL if uninitialized.
 */
QueueHandle_t UartRx_Queue_GetHandle(void);

#ifdef __cplusplus
}
#endif

#endif /* UART_RX_QUEUES_H_ */
