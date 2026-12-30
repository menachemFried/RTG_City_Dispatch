/**
 ******************************************************************************
 * @file           : uart_rx_tasks.h
 * @brief          : Header for uart_rx_tasks.c file.
 ******************************************************************************
 */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef UART_RX_TASKS_H_
#define UART_RX_TASKS_H_

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include <stdbool.h>
#include "main.h"

/* Exported defines ----------------------------------------------------------*/



/* Exported macros -----------------------------------------------------------*/

/* Exported types ------------------------------------------------------------*/

/* Exported constants --------------------------------------------------------*/

/* Exported variables --------------------------------------------------------*/
extern DMA_HandleTypeDef hdma_usart3_rx;

/* Exported functions prototypes ---------------------------------------------*/

/**
 * @brief  Spawns UartRx_Task (DMA + line editor) and UartRx_ProcessCmdTask
 *         (asynchronous FreeRTOS-Plus-CLI command execution).
 * @retval true if both tasks were created successfully, false otherwise.
 */
bool UartRx_Task_Init(void);

/**
 * @brief  Entry point of the UART RX DMA & line-editor task.
 * @param  argument: Optional FreeRTOS task parameter (unused).
 */
void UartRx_Task(void *argument);

/**
 * @brief  Entry point of the CLI command execution task that dequeues
 *         completed command strings and invokes FreeRTOS_CLIProcessCommand().
 * @param  argument: Optional FreeRTOS task parameter (unused).
 */
void UartRx_ProcessCmdTask(void *argument);

#ifdef __cplusplus
}
#endif

#endif /* UART_RX_TASKS_H_ */
