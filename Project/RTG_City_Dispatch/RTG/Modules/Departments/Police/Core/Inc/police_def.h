/**
 ******************************************************************************
 * @file           : police_def.h
 * @brief          : Configuration constants for the Police department module (In, Core, Out).
 ******************************************************************************
 */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef POLICE_DEF_H_
#define POLICE_DEF_H_

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include <stdint.h>
#include "udp_server_def.h"

/* Exported defines ----------------------------------------------------------*/
/* In: 3 severity queues (Critical, Warning, Notice) + 2 counting semaphores */
#define POLICE_CRIT_QUEUE_LEN           (112U)
#define POLICE_WARN_QUEUE_LEN           (128U)
#define POLICE_NOTICE_QUEUE_LEN         (144U)
#define POLICE_EVENTS_SEM_MAX_COUNT     (POLICE_CRIT_QUEUE_LEN + POLICE_WARN_QUEUE_LEN + POLICE_NOTICE_QUEUE_LEN)

/* Out: 1 shared work queue feeding PoliceOfficer worker pool */
#define POLICE_WORK_QUEUE_LEN           (4U)
#define POLICE_WORKER_COUNT             (3U)
#define POLICE_WORKERS_SEM_MAX_COUNT    (POLICE_WORKER_COUNT)
#define POLICE_WORK_BUSY_WAIT_MS        (300U)

/* FreeRTOS task configuration (names <= 15 chars for configMAX_TASK_NAME_LEN == 16) */
#define POLICE_DEPT_TASK_NAME           "PoliceDeptTask"
#define POLICE_DEPT_TASK_STACK_WORDS    (256U)
#define POLICE_DEPT_TASK_PRIORITY       (2U)

#define POLICE_WORKER_NAME_PREFIX       "PoliceOfficer"
#define POLICE_WORKER_STACK_WORDS       (384U)
#define POLICE_WORKER_PRIORITY          (1U)

/* Exported macros -----------------------------------------------------------*/

/* Exported types ------------------------------------------------------------*/

/* Exported constants --------------------------------------------------------*/

/* Exported variables --------------------------------------------------------*/

/* Exported functions prototypes ---------------------------------------------*/

#ifdef __cplusplus
}
#endif

#endif /* POLICE_DEF_H_ */
