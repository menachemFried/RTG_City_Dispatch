/**
 ******************************************************************************
 * @file           : uart_tx_queues.h
 * @brief          : Header for uart_tx_queues.c file.
 ******************************************************************************
 */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef UART_TX_QUEUES_H_
#define UART_TX_QUEUES_H_

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "FreeRTOS.h"
#include "queue.h"
#include "uart_tx_def.h"

/* Exported defines ----------------------------------------------------------*/

/* Exported macros -----------------------------------------------------------*/

/* Exported types ------------------------------------------------------------*/

/* Exported constants --------------------------------------------------------*/

/* Exported variables --------------------------------------------------------*/

/* Exported functions prototypes ---------------------------------------------*/
bool UartTxQueues_Init(void);
QueueHandle_t UartTxQueue_GetHandle(void);

#ifdef __cplusplus
}
#endif

#endif /* UART_TX_QUEUES_H_ */
