/**
 ******************************************************************************
 * @file           : police_queues.h
 * @brief          : Header for police_queues.c file.
 ******************************************************************************
 */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef POLICE_QUEUES_H_
#define POLICE_QUEUES_H_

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
 * @brief  Creates the 3 Police severity queues (Dispatcher -> Police_DepartmentTask)
 *         and the single work queue (Police_DepartmentTask -> 3 worker tasks).
 * @retval true if all 4 queues were created successfully, false otherwise.
 */
bool Police_Queues_Init(void);

/**
 * @brief  Returns the handle of the Police queue for the given severity.
 * @param  severity: CityEvent_Severity_t value (1..3).
 * @retval QueueHandle_t, or NULL if invalid or uninitialized.
 */
QueueHandle_t Police_SevQueue_GetHandle(CityEvent_Severity_t severity);

/**
 * @brief  Returns the handle of the shared Police worker queue.
 * @retval QueueHandle_t, or NULL if uninitialized.
 */
QueueHandle_t Police_WorkQueue_GetHandle(void);

#ifdef __cplusplus
}
#endif

#endif /* POLICE_QUEUES_H_ */
