/**
 ******************************************************************************
 * @file           : ambulance_in_semaphores.h
 * @brief          : Counting semaphores coordinating Ambulance In events and free workers.
 ******************************************************************************
 */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef AMBULANCE_IN_SEMAPHORES_H_
#define AMBULANCE_IN_SEMAPHORES_H_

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
 * @brief  Creates the two Ambulance In counting semaphores:
 *         1. Events semaphore (initial 0, max AMBULANCE_EVENTS_SEM_MAX_COUNT):
 *            signaled by Dispatcher via Ambulance_SendEvent() when an event is queued.
 *         2. Workers semaphore (initial AMBULANCE_WORKER_COUNT, max AMBULANCE_WORKERS_SEM_MAX_COUNT):
 *            tracks how many worker tasks are currently idle/available.
 * @retval true if both semaphores were allocated successfully, false on error or re-init.
 */
bool Ambulance_InSemaphores_Init(void);

/**
 * @brief  Returns the handle of the Ambulance pending-events counting semaphore.
 * @retval SemaphoreHandle_t instance, or NULL if uninitialized.
 */
SemaphoreHandle_t Ambulance_InSemaphore_GetEventsHandle(void);

/**
 * @brief  Returns the handle of the Ambulance free-workers counting semaphore.
 * @retval SemaphoreHandle_t instance, or NULL if uninitialized.
 */
SemaphoreHandle_t Ambulance_InSemaphore_GetWorkersHandle(void);

#ifdef __cplusplus
}
#endif

#endif /* AMBULANCE_IN_SEMAPHORES_H_ */
