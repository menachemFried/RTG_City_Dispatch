/**
 ******************************************************************************
 * @file           : uart_rx_cmd_task.h
 * @brief          : Header for the Out FreeRTOS-Plus-CLI command execution task.
 ******************************************************************************
 */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef UART_RX_CMD_TASK_H_
#define UART_RX_CMD_TASK_H_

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
 * @brief  Spawns UartRx_ProcessCmdTask (lower priority, executes CLI commands).
 * @retval true if xTaskCreate returned pdPASS, false on error or re-init.
 */
bool UartRx_CmdTask_Init(void);

/**
 * @brief  Main loop of UartRx_ProcessCmdTask: pops completed commands from the
 *         Out CLI command queue and runs FreeRTOS_CLIProcessCommand().
 * @param  argument: Optional FreeRTOS task parameter (unused).
 */
void UartRx_ProcessCmdTask(void *argument);

#ifdef __cplusplus
}
#endif

#endif /* UART_RX_CMD_TASK_H_ */
