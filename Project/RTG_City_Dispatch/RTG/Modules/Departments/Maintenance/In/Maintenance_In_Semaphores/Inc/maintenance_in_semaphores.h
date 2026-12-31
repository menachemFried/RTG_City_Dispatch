/**
 ******************************************************************************
 * @file           : maintenance_in_semaphores.h
 * @brief          : Counting semaphores coordinating Maintenance In events and free workers.
 ******************************************************************************
 */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef MAINTENANCE_IN_SEMAPHORES_H_
#define MAINTENANCE_IN_SEMAPHORES_H_

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include <stdbool.h>
#include "FreeRTOS.h"
#include "semphr.h"

/* Exported defines ----------------------------------------------------------*/

/* Exported macros -----------------------------------------------------------*/

/* Exported types ------------------------------------------------------------*/

/* Exported constants --------------------------------------------------------*/

/* Exported variables --------------------------------------------------------*/

/* Exported functions prototypes ---------------------------------------------*/
/**
 * @brief  Creates the two Maintenance In counting semaphores:
 *         1. Events semaphore (initial 0, max MAINTENANCE_EVENTS_SEM_MAX_COUNT):
 *            signaled by Dispatcher via Maintenance_SendEvent() when an event is queued.
 *         2. Workers semaphore (initial MAINTENANCE_WORKER_COUNT, max MAINTENANCE_WORKERS_SEM_MAX_COUNT):
 *            tracks how many worker tasks are currently idle/available.
 * @retval true if both semaphores were allocated successfully, false on error or re-init.
 */
bool Maintenance_InSemaphores_Init(void);

/**
 * @brief  Returns the handle of the Maintenance pending-events counting semaphore.
 * @retval SemaphoreHandle_t instance, or NULL if uninitialized.
 */
SemaphoreHandle_t Maintenance_InSemaphore_GetEventsHandle(void);

/**
 * @brief  Returns the handle of the Maintenance free-workers counting semaphore.
 * @retval SemaphoreHandle_t instance, or NULL if uninitialized.
 */
SemaphoreHandle_t Maintenance_InSemaphore_GetWorkersHandle(void);

#ifdef __cplusplus
}
#endif

#endif /* MAINTENANCE_IN_SEMAPHORES_H_ */
