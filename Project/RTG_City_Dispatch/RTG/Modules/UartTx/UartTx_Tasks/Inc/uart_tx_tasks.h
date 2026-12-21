/**
 ******************************************************************************
 * @file           : uart_tx_tasks.h
 * @brief          : Header for uart_tx_tasks.c file.
 ******************************************************************************
 */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef UART_TX_TASKS_H_
#define UART_TX_TASKS_H_

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "FreeRTOS.h"
#include "task.h"
#include "uart_tx_def.h"

/* Exported defines ----------------------------------------------------------*/

/* Exported macros -----------------------------------------------------------*/

/* Exported types ------------------------------------------------------------*/

/* Exported constants --------------------------------------------------------*/

/* Exported variables --------------------------------------------------------*/

/* Exported functions prototypes ---------------------------------------------*/
bool UartTxTasks_Init(void);
void UartTx_Task(void *argument);

#ifdef __cplusplus
}
#endif

#endif /* UART_TX_TASKS_H_ */
