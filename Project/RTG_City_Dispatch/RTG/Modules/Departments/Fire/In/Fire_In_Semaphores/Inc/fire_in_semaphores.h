/**
 ******************************************************************************
 * @file           : fire_in_semaphores.h
 * @brief          : Counting semaphores coordinating Fire In events and free workers.
 ******************************************************************************
 */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef FIRE_IN_SEMAPHORES_H_
#define FIRE_IN_SEMAPHORES_H_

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
 * @brief  Creates the two Fire In counting semaphores:
 *         1. Events semaphore (initial 0, max FIRE_EVENTS_SEM_MAX_COUNT):
 *            signaled by Dispatcher via Fire_SendEvent() when an event is queued.
 *         2. Workers semaphore (initial FIRE_WORKER_COUNT, max FIRE_WORKERS_SEM_MAX_COUNT):
 *            tracks how many worker tasks are currently idle/available.
 * @retval true if both semaphores were allocated successfully, false on error or re-init.
 */
bool Fire_InSemaphores_Init(void);

/**
 * @brief  Returns the handle of the Fire pending-events counting semaphore.
 * @retval SemaphoreHandle_t instance, or NULL if uninitialized.
 */
SemaphoreHandle_t Fire_InSemaphore_GetEventsHandle(void);

/**
 * @brief  Returns the handle of the Fire free-workers counting semaphore.
 * @retval SemaphoreHandle_t instance, or NULL if uninitialized.
 */
SemaphoreHandle_t Fire_InSemaphore_GetWorkersHandle(void);

#ifdef __cplusplus
}
#endif

#endif /* FIRE_IN_SEMAPHORES_H_ */
