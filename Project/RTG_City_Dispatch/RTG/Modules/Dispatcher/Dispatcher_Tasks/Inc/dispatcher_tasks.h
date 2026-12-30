/**
 ******************************************************************************
 * @file           : dispatcher_tasks.h
 * @brief          : Header for dispatcher_tasks.c file.
 ******************************************************************************
 */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef DISPATCHER_TASKS_H_
#define DISPATCHER_TASKS_H_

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
 * @brief  Spawns the FreeRTOS Dispatcher routing task.
 * @retval true if task creation succeeded, false otherwise.
 */
bool Dispatcher_Task_Init(void);

/**
 * @brief  Receives events from UdpServer queue and routes them to departments.
 * @param  argument: Optional FreeRTOS task parameter (unused).
 */
void Dispatcher_Task(void *argument);

#ifdef __cplusplus
}
#endif

#endif /* DISPATCHER_TASKS_H_ */
