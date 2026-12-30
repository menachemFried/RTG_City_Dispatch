/**
 ******************************************************************************
 * @file           : maintenance_queues.h
 * @brief          : Header for maintenance_queues.c file.
 ******************************************************************************
 */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef MAINTENANCE_QUEUES_H_
#define MAINTENANCE_QUEUES_H_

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
 * @brief  Creates the 3 Maintenance severity queues (Dispatcher -> Maintenance_DepartmentTask)
 *         and the single work queue (Maintenance_DepartmentTask -> 3 worker tasks).
 * @retval true if all 4 queues were created successfully, false otherwise.
 */
bool Maintenance_Queues_Init(void);

/**
 * @brief  Returns the handle of the Maintenance queue for the given severity.
 * @param  severity: CityEvent_Severity_t value (1..3).
 * @retval QueueHandle_t, or NULL if invalid or uninitialized.
 */
QueueHandle_t Maintenance_SevQueue_GetHandle(CityEvent_Severity_t severity);

/**
 * @brief  Returns the handle of the shared Maintenance worker queue.
 * @retval QueueHandle_t, or NULL if uninitialized.
 */
QueueHandle_t Maintenance_WorkQueue_GetHandle(void);

#ifdef __cplusplus
}
#endif

#endif /* MAINTENANCE_QUEUES_H_ */
