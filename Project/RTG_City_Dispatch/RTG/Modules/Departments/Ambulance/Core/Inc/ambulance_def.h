/**
 ******************************************************************************
 * @file           : ambulance_def.h
 * @brief          : Configuration constants for the Ambulance department module (In, Core, Out).
 ******************************************************************************
 */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef AMBULANCE_DEF_H_
#define AMBULANCE_DEF_H_

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include <stdint.h>
#include "udp_server_def.h"

/* Exported defines ----------------------------------------------------------*/
/* In: 3 severity queues (Critical, Warning, Notice) + 2 counting semaphores */
#define AMBULANCE_CRIT_QUEUE_LEN           (112U)
#define AMBULANCE_WARN_QUEUE_LEN           (128U)
#define AMBULANCE_NOTICE_QUEUE_LEN         (144U)
#define AMBULANCE_EVENTS_SEM_MAX_COUNT     (AMBULANCE_CRIT_QUEUE_LEN + AMBULANCE_WARN_QUEUE_LEN + AMBULANCE_NOTICE_QUEUE_LEN)

/* Out: 1 shared work queue feeding Ambulance worker pool */
#define AMBULANCE_WORK_QUEUE_LEN           (4U)
#define AMBULANCE_WORKER_COUNT             (3U)
#define AMBULANCE_WORKERS_SEM_MAX_COUNT    (AMBULANCE_WORKER_COUNT)
#define AMBULANCE_WORK_BUSY_WAIT_MS        (300U)

/* FreeRTOS task configuration (names <= 15 chars for configMAX_TASK_NAME_LEN == 16) */
#define AMBULANCE_DEPT_TASK_NAME           "AmbulDeptTask"
#define AMBULANCE_DEPT_TASK_STACK_WORDS    (256U)
#define AMBULANCE_DEPT_TASK_PRIORITY       (2U)

#define AMBULANCE_WORKER_NAME_PREFIX       "Ambulance"
#define AMBULANCE_WORKER_STACK_WORDS       (384U)
#define AMBULANCE_WORKER_PRIORITY          (1U)

/* Exported macros -----------------------------------------------------------*/

/* Exported types ------------------------------------------------------------*/

/* Exported constants --------------------------------------------------------*/

/* Exported variables --------------------------------------------------------*/

/* Exported functions prototypes ---------------------------------------------*/

#ifdef __cplusplus
}
#endif

#endif /* AMBULANCE_DEF_H_ */
