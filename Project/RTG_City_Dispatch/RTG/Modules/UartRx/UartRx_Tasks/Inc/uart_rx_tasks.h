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

/*
 * @brief Size of the circular buffer used by the DMA for UART reception.
 * @note  A larger buffer provides more tolerance to processing latency,
 *        preventing data loss if the parser task is delayed by higher-priority tasks.
 *        A size of 256 or 512 is a reasonable starting point.
 */
#define DMA_RX_BUFFER_SIZE         256

/*
 * @brief Size of the linear buffer used for assembling commands before parsing.
 * @note  This defines the maximum length of a single command the system can handle,
 *        including the delimiter.
 */
#define CMD_ASSEMBLY_BUFFER_SIZE   128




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
