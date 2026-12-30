/**
 ******************************************************************************
 * @file           : fire_semaphores.h
 * @brief          : Header for fire_semaphores.c file.
 ******************************************************************************
 */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef FIRE_SEMAPHORES_H_
#define FIRE_SEMAPHORES_H_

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
 * @brief  Creates the counting semaphore signaling pending events in the
 *         3 Fire severity queues (Critical, Warning, Notice).
 * @retval true if semaphore creation succeeded, false otherwise.
 */
bool Fire_Semaphore_Init(void);

/**
 * @brief  Returns the handle of the Fire counting semaphore.
 * @retval SemaphoreHandle_t, or NULL if uninitialized.
 */
SemaphoreHandle_t Fire_Semaphore_GetHandle(void);

#ifdef __cplusplus
}
#endif

#endif /* FIRE_SEMAPHORES_H_ */
