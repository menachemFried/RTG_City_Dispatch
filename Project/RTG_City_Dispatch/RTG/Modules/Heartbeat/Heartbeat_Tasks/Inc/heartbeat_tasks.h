/**
 ******************************************************************************
 * @file           : heartbeat_tasks.h
 * @brief          : Header for heartbeat_tasks.c file.
 ******************************************************************************
 */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef HEARTBEAT_TASKS_H_
#define HEARTBEAT_TASKS_H_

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
 * @brief  Spawns the FreeRTOS Heartbeat LED task.
 * @retval true if task creation succeeded, false otherwise.
 */
bool Heartbeat_Task_Init(void);

/**
 * @brief  Periodically toggles the onboard heartbeat LED in blocking mode.
 * @param  argument: Optional FreeRTOS task parameter (unused).
 */
void Heartbeat_Task(void *argument);

#ifdef __cplusplus
}
#endif

#endif /* HEARTBEAT_TASKS_H_ */
