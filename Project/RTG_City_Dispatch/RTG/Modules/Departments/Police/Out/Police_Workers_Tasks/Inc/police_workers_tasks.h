/**
 ******************************************************************************
 * @file           : police_workers_tasks.h
 * @brief          : Thread pool of 3 worker tasks consuming the Police Out work queue.
 ******************************************************************************
 */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef POLICE_WORKERS_TASKS_H_
#define POLICE_WORKERS_TASKS_H_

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
 * @brief  Spawns POLICE_WORKER_COUNT (3) Police_OfficerTask instances sharing the Police Out queue.
 * @retval true if all worker tasks were created, false on error or re-init.
 */
bool Police_WorkersTasks_Init(void);

/**
 * @brief  Entry point for each Police worker task instance (1..3).
 *         Sleeps blocked on the Out work queue when idle; when an event arrives,
 *         logs its details via RTG_PRINTF, performs a 300 ms busy wait, and
 *         signals the Police In free-workers semaphore when done.
 * @param  argument: 1-based worker ID cast from uintptr_t.
 */
void Police_OfficerTask(void *argument);

#ifdef __cplusplus
}
#endif

#endif /* POLICE_WORKERS_TASKS_H_ */
