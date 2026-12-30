/**
 ******************************************************************************
 * @file           : maintenance_def.h
 * @brief          : Configuration constants for the Maintenance department module.
 ******************************************************************************
 */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef MAINTENANCE_DEF_H_
#define MAINTENANCE_DEF_H_

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include <stdint.h>
#include "udp_server_def.h"

/* Exported defines ----------------------------------------------------------*/

/* Exported macros -----------------------------------------------------------*/

/* Exported types ------------------------------------------------------------*/

/* Exported constants --------------------------------------------------------*/

/* Exported variables --------------------------------------------------------*/

/* Exported functions prototypes ---------------------------------------------*/

#define MAINTENANCE_SEV_QUEUE_LEN            (8U)
#define MAINTENANCE_SEM_MAX_COUNT            (MAINTENANCE_SEV_QUEUE_LEN * CITY_EVENT_SEV_COUNT)
#define MAINTENANCE_WORK_QUEUE_LEN           (8U)
#define MAINTENANCE_WORKER_COUNT             (3U)
#define MAINTENANCE_WORK_BUSY_WAIT_MS        (300U)

/* Keep FreeRTOS task names <= 15 chars (configMAX_TASK_NAME_LEN == 16) */
#define MAINTENANCE_DEPT_TASK_NAME           "MaintDeptTask"
#define MAINTENANCE_DEPT_TASK_STACK_WORDS    (256U)
#define MAINTENANCE_DEPT_TASK_PRIORITY       (2U)

#define MAINTENANCE_WORKER_NAME_PREFIX       "Technician"
#define MAINTENANCE_WORKER_STACK_WORDS       (384U)
#define MAINTENANCE_WORKER_PRIORITY          (1U)

#ifdef __cplusplus
}
#endif

#endif /* MAINTENANCE_DEF_H_ */
