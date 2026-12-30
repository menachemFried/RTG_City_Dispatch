/**
 ******************************************************************************
 * @file           : fire_queues.h
 * @brief          : Header for fire_queues.c file.
 ******************************************************************************
 */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef FIRE_QUEUES_H_
#define FIRE_QUEUES_H_

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include <stdbool.h>
#include "FreeRTOS.h"
#include "queue.h"
#include "udp_server_def.h"

/* Exported defines ----------------------------------------------------------*/

/* Exported macros -----------------------------------------------------------*/

/* Exported types ------------------------------------------------------------*/

/* Exported constants --------------------------------------------------------*/

/* Exported variables --------------------------------------------------------*/

/* Exported functions prototypes ---------------------------------------------*/

/**
 * @brief  Creates the 3 Fire severity queues (Dispatcher -> Fire_DepartmentTask)
 *         and the single work queue (Fire_DepartmentTask -> 3 worker tasks).
 * @retval true if all 4 queues were created successfully, false otherwise.
 */
bool Fire_Queues_Init(void);

/**
 * @brief  Returns the handle of the Fire queue for the given severity.
 * @param  severity: CityEvent_Severity_t value (1..3).
 * @retval QueueHandle_t, or NULL if invalid or uninitialized.
 */
QueueHandle_t Fire_SevQueue_GetHandle(CityEvent_Severity_t severity);

/**
 * @brief  Returns the handle of the shared Fire worker queue.
 * @retval QueueHandle_t, or NULL if uninitialized.
 */
QueueHandle_t Fire_WorkQueue_GetHandle(void);

#ifdef __cplusplus
}
#endif

#endif /* FIRE_QUEUES_H_ */
