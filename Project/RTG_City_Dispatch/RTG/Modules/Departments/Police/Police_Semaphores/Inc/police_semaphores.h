/**
 ******************************************************************************
 * @file           : police_semaphores.h
 * @brief          : Header for police_semaphores.c file.
 ******************************************************************************
 */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef POLICE_SEMAPHORES_H_
#define POLICE_SEMAPHORES_H_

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
 *         3 Police severity queues (Critical, Warning, Notice).
 * @retval true if semaphore creation succeeded, false otherwise.
 */
bool Police_Semaphore_Init(void);

/**
 * @brief  Returns the handle of the Police counting semaphore.
 * @retval SemaphoreHandle_t, or NULL if uninitialized.
 */
SemaphoreHandle_t Police_Semaphore_GetHandle(void);

#ifdef __cplusplus
}
#endif

#endif /* POLICE_SEMAPHORES_H_ */
