/**
 ******************************************************************************
 * @file           : police_dep_task.h
 * @brief          : Core department routing task for the Police module.
 ******************************************************************************
 */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef POLICE_DEP_TASK_H_
#define POLICE_DEP_TASK_H_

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
 * @brief  Spawns Police_DepartmentTask, which drains the 3 In severity queues
 *         in strict priority order and forwards events to the Out work queue.
 * @retval true if xTaskCreate returned pdPASS, false on error or re-init.
 */
bool Police_DepTask_Init(void);

/**
 * @brief  Main loop of Police_DepartmentTask.
 *         Waits on the In events semaphore and the free-workers semaphore so
 *         events accumulate in the 3 severity queues while all workers are busy,
 *         then pops the highest-severity event (Critical -> Warning -> Notice)
 *         and sends it to the Out work queue.
 * @param  argument: Optional FreeRTOS task parameter (unused).
 */
void Police_DepartmentTask(void *argument);

#ifdef __cplusplus
}
#endif

#endif /* POLICE_DEP_TASK_H_ */
