/**
 ******************************************************************************
 * @file           : uart_rx_out_queue.h
 * @brief          : Header for uart_rx_out_queue.c file.
 ******************************************************************************
 */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef UART_RX_OUT_QUEUE_H_
#define UART_RX_OUT_QUEUE_H_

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
 * @brief  Creates the FreeRTOS command queue holding UartRx_QueueMsg_t items
 *         passed by copy.
 * @retval true if allocated successfully, false on heap exhaustion or re-init.
 */
bool UartRx_OutQueue_Init(void);

/**
 * @brief  Returns the CLI command queue handle to producer and consumer tasks.
 * @retval QueueHandle_t instance, or NULL if uninitialized.
 */
QueueHandle_t UartRx_OutQueue_GetHandle(void);

#ifdef __cplusplus
}
#endif

#endif /* UART_RX_OUT_QUEUE_H_ */
