/**
 ******************************************************************************
 * @file           : maintenance_tasks.h
 * @brief          : Header for maintenance_tasks.c file.
 ******************************************************************************
 */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef MAINTENANCE_TASKS_H_
#define MAINTENANCE_TASKS_H_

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
 * @brief  Spawns Maintenance_DepartmentTask and MAINTENANCE_WORKER_COUNT Maintenance_TechnicianTask instances.
 * @retval true if all tasks were created successfully, false otherwise.
 */
bool Maintenance_Tasks_Init(void);

/**
 * @brief  Takes counting semaphore, pops highest-severity event first
 *         (Critical -> Warning -> Notice), and forwards it to the work queue.
 */
void Maintenance_DepartmentTask(void *argument);

/**
 * @brief  Worker task (3 instances) sharing the Maintenance work queue.
 *         Blocks when idle; on event logs via RTG_PRINTF and busy-waits 300 ms.
 */
void Maintenance_TechnicianTask(void *argument);

#ifdef __cplusplus
}
#endif

#endif /* MAINTENANCE_TASKS_H_ */
