/**
 ******************************************************************************
 * @file           : ambulance_tasks.h
 * @brief          : Header for ambulance_tasks.c file.
 ******************************************************************************
 */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef AMBULANCE_TASKS_H_
#define AMBULANCE_TASKS_H_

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
 * @brief  Spawns Ambulance_DepartmentTask and AMBULANCE_WORKER_COUNT Ambulance_UnitTask instances.
 * @retval true if all tasks were created successfully, false otherwise.
 */
bool Ambulance_Tasks_Init(void);

/**
 * @brief  Takes counting semaphore, pops highest-severity event first
 *         (Critical -> Warning -> Notice), and forwards it to the work queue.
 */
void Ambulance_DepartmentTask(void *argument);

/**
 * @brief  Worker task (3 instances) sharing the Ambulance work queue.
 *         Blocks when idle; on event logs via RTG_PRINTF and busy-waits 300 ms.
 */
void Ambulance_UnitTask(void *argument);

#ifdef __cplusplus
}
#endif

#endif /* AMBULANCE_TASKS_H_ */
