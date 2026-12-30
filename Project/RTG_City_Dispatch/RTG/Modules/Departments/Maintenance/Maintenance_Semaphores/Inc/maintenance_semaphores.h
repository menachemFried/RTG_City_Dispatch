/**
 ******************************************************************************
 * @file           : maintenance_semaphores.h
 * @brief          : Header for maintenance_semaphores.c file.
 ******************************************************************************
 */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef MAINTENANCE_SEMAPHORES_H_
#define MAINTENANCE_SEMAPHORES_H_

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
 *         3 Maintenance severity queues (Critical, Warning, Notice).
 * @retval true if semaphore creation succeeded, false otherwise.
 */
bool Maintenance_Semaphore_Init(void);

/**
 * @brief  Returns the handle of the Maintenance counting semaphore.
 * @retval SemaphoreHandle_t, or NULL if uninitialized.
 */
SemaphoreHandle_t Maintenance_Semaphore_GetHandle(void);

#ifdef __cplusplus
}
#endif

#endif /* MAINTENANCE_SEMAPHORES_H_ */
