/**
 ******************************************************************************
 * @file           : fire_def.h
 * @brief          : Configuration constants for the Fire department module.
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

/* Exported macros -----------------------------------------------------------*/

/* Exported types ------------------------------------------------------------*/

/* Exported constants --------------------------------------------------------*/

/* Exported variables --------------------------------------------------------*/

/* Exported functions prototypes ---------------------------------------------*/

#define FIRE_SEV_QUEUE_LEN            (8U)
#define FIRE_SEM_MAX_COUNT            (FIRE_SEV_QUEUE_LEN * CITY_EVENT_SEV_COUNT)
#define FIRE_WORK_QUEUE_LEN           (8U)
#define FIRE_WORKER_COUNT             (3U)
#define FIRE_WORK_BUSY_WAIT_MS        (300U)

/* Keep FreeRTOS task names <= 15 chars (configMAX_TASK_NAME_LEN == 16) */
#define FIRE_DEPT_TASK_NAME           "FireDeptTask"
#define FIRE_DEPT_TASK_STACK_WORDS    (256U)
#define FIRE_DEPT_TASK_PRIORITY       (2U)

#define FIRE_WORKER_NAME_PREFIX       "Firefighter"
#define FIRE_WORKER_STACK_WORDS       (384U)
#define FIRE_WORKER_PRIORITY          (1U)

#ifdef __cplusplus
}
#endif

#endif /* FIRE_DEF_H_ */
