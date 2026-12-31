/**
 ******************************************************************************
 * @file           : maintenance_dep_task.h
 * @brief          : Core department routing task for the Maintenance module.
 ******************************************************************************
 */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef MAINTENANCE_DEP_TASK_H_
#define MAINTENANCE_DEP_TASK_H_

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
 * @brief  Spawns Maintenance_DepartmentTask, which drains the 3 In severity queues
 *         in strict priority order and forwards events to the Out work queue.
 * @retval true if xTaskCreate returned pdPASS, false on error or re-init.
 */
bool Maintenance_DepTask_Init(void);

/**
 * @brief  Main loop of Maintenance_DepartmentTask.
 *         Waits on the In events semaphore and the free-workers semaphore so
 *         events accumulate in the 3 severity queues while all workers are busy,
 *         then pops the highest-severity event (Critical -> Warning -> Notice)
 *         and sends it to the Out work queue.
 * @param  argument: Optional FreeRTOS task parameter (unused).
 */
void Maintenance_DepartmentTask(void *argument);

#ifdef __cplusplus
}
#endif

#endif /* MAINTENANCE_DEP_TASK_H_ */
