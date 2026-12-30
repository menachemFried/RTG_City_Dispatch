/**
 ******************************************************************************
 * @file           : fire_tasks.h
 * @brief          : Header for fire_tasks.c file.
 ******************************************************************************
 */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef FIRE_TASKS_H_
#define FIRE_TASKS_H_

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
 * @brief  Spawns Fire_DepartmentTask and FIRE_WORKER_COUNT Fire_FirefighterTask instances.
 * @retval true if all tasks were created successfully, false otherwise.
 */
bool Fire_Tasks_Init(void);

/**
 * @brief  Takes counting semaphore, pops highest-severity event first
 *         (Critical -> Warning -> Notice), and forwards it to the work queue.
 */
void Fire_DepartmentTask(void *argument);

/**
 * @brief  Worker task (3 instances) sharing the Fire work queue.
 *         Blocks when idle; on event logs via RTG_PRINTF and busy-waits 300 ms.
 */
void Fire_FirefighterTask(void *argument);

#ifdef __cplusplus
}
#endif

#endif /* FIRE_TASKS_H_ */
