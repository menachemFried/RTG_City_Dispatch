/**
 ******************************************************************************
 * @file           : police_tasks.h
 * @brief          : Header for police_tasks.c file.
 ******************************************************************************
 */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef POLICE_TASKS_H_
#define POLICE_TASKS_H_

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
 * @brief  Spawns Police_DepartmentTask and POLICE_WORKER_COUNT Police_OfficerTask instances.
 * @retval true if all tasks were created successfully, false otherwise.
 */
bool Police_Tasks_Init(void);

/**
 * @brief  Takes counting semaphore, pops highest-severity event first
 *         (Critical -> Warning -> Notice), and forwards it to the work queue.
 */
void Police_DepartmentTask(void *argument);

/**
 * @brief  Worker task (3 instances) sharing the Police work queue.
 *         Blocks when idle; on event logs via RTG_PRINTF and busy-waits 300 ms.
 */
void Police_OfficerTask(void *argument);

#ifdef __cplusplus
}
#endif

#endif /* POLICE_TASKS_H_ */
