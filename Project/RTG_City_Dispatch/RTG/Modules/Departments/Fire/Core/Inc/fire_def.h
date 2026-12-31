/**
 ******************************************************************************
 * @file           : fire_def.h
 * @brief          : Configuration constants for the Fire department module (In, Core, Out).
 ******************************************************************************
 */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef FIRE_DEF_H_
#define FIRE_DEF_H_

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include <stdint.h>
#include "udp_server_def.h"

/* Exported defines ----------------------------------------------------------*/
/* In: 3 severity queues (Critical, Warning, Notice) + 2 counting semaphores */
#define FIRE_SEV_QUEUE_LEN            (8U)
#define FIRE_EVENTS_SEM_MAX_COUNT     (FIRE_SEV_QUEUE_LEN * CITY_EVENT_SEV_COUNT)

/* Out: 1 shared work queue feeding Firefighter worker pool */
#define FIRE_WORK_QUEUE_LEN           (8U)
#define FIRE_WORKER_COUNT             (3U)
#define FIRE_WORKERS_SEM_MAX_COUNT    (FIRE_WORKER_COUNT)
#define FIRE_WORK_BUSY_WAIT_MS        (300U)

/* FreeRTOS task configuration (names <= 15 chars for configMAX_TASK_NAME_LEN == 16) */
#define FIRE_DEPT_TASK_NAME           "FireDeptTask"
#define FIRE_DEPT_TASK_STACK_WORDS    (256U)
#define FIRE_DEPT_TASK_PRIORITY       (2U)

#define FIRE_WORKER_NAME_PREFIX       "Firefighter"
#define FIRE_WORKER_STACK_WORDS       (384U)
#define FIRE_WORKER_PRIORITY          (1U)

/* Exported macros -----------------------------------------------------------*/

/* Exported types ------------------------------------------------------------*/

/* Exported constants --------------------------------------------------------*/

/* Exported variables --------------------------------------------------------*/

/* Exported functions prototypes ---------------------------------------------*/

#ifdef __cplusplus
}
#endif

#endif /* FIRE_DEF_H_ */
