/**
 ******************************************************************************
 * @file           : ambulance_semaphores.h
 * @brief          : Header for ambulance_semaphores.c file.
 ******************************************************************************
 */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef AMBULANCE_SEMAPHORES_H_
#define AMBULANCE_SEMAPHORES_H_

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
 *         3 Ambulance severity queues (Critical, Warning, Notice).
 * @retval true if semaphore creation succeeded, false otherwise.
 */
bool Ambulance_Semaphore_Init(void);

/**
 * @brief  Returns the handle of the Ambulance counting semaphore.
 * @retval SemaphoreHandle_t, or NULL if uninitialized.
 */
SemaphoreHandle_t Ambulance_Semaphore_GetHandle(void);

#ifdef __cplusplus
}
#endif

#endif /* AMBULANCE_SEMAPHORES_H_ */
