/**
 ******************************************************************************
 * @file           : uart_rx_task.h
 * @brief          : Header for the Core UART RX DMA & line-editor task.
 ******************************************************************************
 */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef UART_RX_TASK_H_
#define UART_RX_TASK_H_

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
 * @brief  Spawns UartRx_Task (DMA buffer extraction & CLI line editor).
 * @retval true if xTaskCreate returned pdPASS, false on error or re-init.
 */
bool UartRx_Task_Init(void);

/**
 * @brief  Main loop of UartRx_Task: waits on the RX binary semaphore,
 *         invalidates D-Cache, and feeds new bytes to UartRx_ProcessData().
 * @param  argument: Optional FreeRTOS task parameter (unused).
 */
void UartRx_Task(void *argument);

#ifdef __cplusplus
}
#endif

#endif /* UART_RX_TASK_H_ */
