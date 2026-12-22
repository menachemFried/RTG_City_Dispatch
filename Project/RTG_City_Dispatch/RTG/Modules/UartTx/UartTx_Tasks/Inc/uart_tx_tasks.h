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
#include <stdbool.h>

/* Exported defines ----------------------------------------------------------*/

/* Exported macros -----------------------------------------------------------*/

/* Exported types ------------------------------------------------------------*/

/* Exported constants --------------------------------------------------------*/

/* Exported variables --------------------------------------------------------*/

/* Exported functions prototypes ---------------------------------------------*/

/**
 * @brief  Spawns the FreeRTOS UART TX gatekeeper task.
 * @retval true if task creation succeeded, false otherwise.
 */
bool UartTx_Task_Init(void);

/**
 * @brief  Entry point of the UART TX gatekeeper task.
 * @param  argument: Optional FreeRTOS task parameter (unused).
 */
void UartTx_Task(void *argument);

#ifdef __cplusplus
}
#endif

#endif /* UART_TX_TASKS_H_ */
