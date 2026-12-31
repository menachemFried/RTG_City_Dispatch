/**
 ******************************************************************************
 * @file           : maintenance_def.h
 * @brief          : Configuration constants for the Maintenance department module (In, Core, Out).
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
/* In: 3 severity queues (Critical, Warning, Notice) + 2 counting semaphores */
#define MAINTENANCE_CRIT_QUEUE_LEN           (112U)
#define MAINTENANCE_WARN_QUEUE_LEN           (128U)
#define MAINTENANCE_NOTICE_QUEUE_LEN         (144U)
#define MAINTENANCE_EVENTS_SEM_MAX_COUNT     (MAINTENANCE_CRIT_QUEUE_LEN + MAINTENANCE_WARN_QUEUE_LEN + MAINTENANCE_NOTICE_QUEUE_LEN)

/* Out: 1 shared work queue feeding Technician worker pool */
#define MAINTENANCE_WORK_QUEUE_LEN           (4U)
#define MAINTENANCE_WORKER_COUNT             (3U)
#define MAINTENANCE_WORKERS_SEM_MAX_COUNT    (MAINTENANCE_WORKER_COUNT)
#define MAINTENANCE_WORK_BUSY_WAIT_MS        (300U)

/* FreeRTOS task configuration (names <= 15 chars for configMAX_TASK_NAME_LEN == 16) */
#define MAINTENANCE_DEPT_TASK_NAME           "MaintDeptTask"
#define MAINTENANCE_DEPT_TASK_STACK_WORDS    (256U)
#define MAINTENANCE_DEPT_TASK_PRIORITY       (2U)

#define MAINTENANCE_WORKER_NAME_PREFIX       "Technician"
#define MAINTENANCE_WORKER_STACK_WORDS       (384U)
#define MAINTENANCE_WORKER_PRIORITY          (1U)

/* Exported macros -----------------------------------------------------------*/

/* Exported types ------------------------------------------------------------*/

/* Exported constants --------------------------------------------------------*/

/* Exported variables --------------------------------------------------------*/

/* Exported functions prototypes ---------------------------------------------*/

#ifdef __cplusplus
}
#endif

#endif /* MAINTENANCE_DEF_H_ */
