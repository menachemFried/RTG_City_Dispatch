/**
 ******************************************************************************
 * @file           : police_def.h
 * @brief          : Configuration constants for the Police department module.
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

/* Exported macros -----------------------------------------------------------*/

/* Exported types ------------------------------------------------------------*/

/* Exported constants --------------------------------------------------------*/

/* Exported variables --------------------------------------------------------*/

/* Exported functions prototypes ---------------------------------------------*/

#define POLICE_SEV_QUEUE_LEN            (8U)
#define POLICE_SEM_MAX_COUNT            (POLICE_SEV_QUEUE_LEN * CITY_EVENT_SEV_COUNT)
#define POLICE_WORK_QUEUE_LEN           (8U)
#define POLICE_WORKER_COUNT             (3U)
#define POLICE_WORK_BUSY_WAIT_MS        (300U)

/* Keep FreeRTOS task names <= 15 chars (configMAX_TASK_NAME_LEN == 16) */
#define POLICE_DEPT_TASK_NAME           "PoliceDeptTask"
#define POLICE_DEPT_TASK_STACK_WORDS    (256U)
#define POLICE_DEPT_TASK_PRIORITY       (2U)

#define POLICE_WORKER_NAME_PREFIX       "PoliceOfficer"
#define POLICE_WORKER_STACK_WORDS       (384U)
#define POLICE_WORKER_PRIORITY          (1U)

#ifdef __cplusplus
}
#endif

#endif /* POLICE_DEF_H_ */
