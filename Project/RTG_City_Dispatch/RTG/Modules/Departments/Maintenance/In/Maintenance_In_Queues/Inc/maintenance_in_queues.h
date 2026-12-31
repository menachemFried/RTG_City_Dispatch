/**
 ******************************************************************************
 * @file           : maintenance_in_queues.h
 * @brief          : Three severity-based input queues (Critical, Warning, Notice) for Maintenance.
 ******************************************************************************
 */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef MAINTENANCE_IN_QUEUES_H_
#define MAINTENANCE_IN_QUEUES_H_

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
 * @brief  Creates the 3 Maintenance In FIFO queues (Critical, Warning, Notice),
 *         with lengths MAINTENANCE_CRIT_QUEUE_LEN, MAINTENANCE_WARN_QUEUE_LEN, and
 *         MAINTENANCE_NOTICE_QUEUE_LEN (CityEvent_Packet_t items by copy).
 * @retval true if all 3 queues were allocated, false on error or re-init.
 */
bool Maintenance_InQueues_Init(void);

/**
 * @brief  Returns the Maintenance In queue handle matching a severity level.
 * @param  severity: CityEvent_Severity_t value (CITY_EVENT_SEV_CRITICAL..NOTICE).
 * @retval QueueHandle_t instance, or NULL if severity is out of range or uninitialized.
 */
QueueHandle_t Maintenance_InQueue_GetHandle(CityEvent_Severity_t severity);

#ifdef __cplusplus
}
#endif

#endif /* MAINTENANCE_IN_QUEUES_H_ */
