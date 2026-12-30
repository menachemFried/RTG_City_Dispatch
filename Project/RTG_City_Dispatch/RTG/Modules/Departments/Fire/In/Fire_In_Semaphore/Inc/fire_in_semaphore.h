/**
 ******************************************************************************
 * @file           : fire_in_semaphore.h
 * @brief          : Counting semaphore signaling pending events across Fire In severity queues.
 ******************************************************************************
 */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef FIRE_IN_SEMAPHORE_H_
#define FIRE_IN_SEMAPHORE_H_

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
 * @brief  Creates the counting semaphore (initial count 0, max FIRE_SEM_MAX_COUNT)
 *         signaled whenever Dispatcher pushes an event into any Fire In queue.
 * @retval true if allocated successfully, false on heap exhaustion or re-init.
 */
bool Fire_InSemaphore_Init(void);

/**
 * @brief  Returns the handle of the Fire In counting semaphore.
 * @retval SemaphoreHandle_t instance, or NULL if uninitialized.
 */
SemaphoreHandle_t Fire_InSemaphore_GetHandle(void);

#ifdef __cplusplus
}
#endif

#endif /* FIRE_IN_SEMAPHORE_H_ */
