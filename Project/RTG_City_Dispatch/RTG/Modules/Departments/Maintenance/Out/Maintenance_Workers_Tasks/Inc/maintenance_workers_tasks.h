/**
 ******************************************************************************
 * @file           : maintenance_workers_tasks.h
 * @brief          : Thread pool of 3 worker tasks consuming the Maintenance Out work queue.
 ******************************************************************************
 */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef MAINTENANCE_WORKERS_TASKS_H_
#define MAINTENANCE_WORKERS_TASKS_H_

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
 * @brief  Spawns MAINTENANCE_WORKER_COUNT (3) Maintenance_TechnicianTask instances sharing the Maintenance Out queue.
 * @retval true if all worker tasks were created, false on error or re-init.
 */
bool Maintenance_WorkersTasks_Init(void);

/**
 * @brief  Entry point for each Maintenance worker task instance (1..3).
 *         Sleeps blocked on the Out work queue when idle; when an event arrives,
 *         logs its details via RTG_PRINTF, performs a 300 ms busy wait, and
 *         signals the Maintenance In free-workers semaphore when done.
 * @param  argument: 1-based worker ID cast from uintptr_t.
 */
void Maintenance_TechnicianTask(void *argument);

#ifdef __cplusplus
}
#endif

#endif /* MAINTENANCE_WORKERS_TASKS_H_ */
