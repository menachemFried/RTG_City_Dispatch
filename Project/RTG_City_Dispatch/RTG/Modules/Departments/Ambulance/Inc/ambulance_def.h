/**
 ******************************************************************************
 * @file           : ambulance_def.h
 * @brief          : Configuration constants for the Ambulance department module.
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

/* Exported macros -----------------------------------------------------------*/

/* Exported types ------------------------------------------------------------*/

/* Exported constants --------------------------------------------------------*/

/* Exported variables --------------------------------------------------------*/

/* Exported functions prototypes ---------------------------------------------*/

#define AMBULANCE_SEV_QUEUE_LEN            (8U)
#define AMBULANCE_SEM_MAX_COUNT            (AMBULANCE_SEV_QUEUE_LEN * CITY_EVENT_SEV_COUNT)
#define AMBULANCE_WORK_QUEUE_LEN           (8U)
#define AMBULANCE_WORKER_COUNT             (3U)
#define AMBULANCE_WORK_BUSY_WAIT_MS        (300U)

/* Keep FreeRTOS task names <= 15 chars (configMAX_TASK_NAME_LEN == 16) */
#define AMBULANCE_DEPT_TASK_NAME           "AmbulDeptTask"
#define AMBULANCE_DEPT_TASK_STACK_WORDS    (256U)
#define AMBULANCE_DEPT_TASK_PRIORITY       (2U)

#define AMBULANCE_WORKER_NAME_PREFIX       "Ambulance"
#define AMBULANCE_WORKER_STACK_WORDS       (384U)
#define AMBULANCE_WORKER_PRIORITY          (1U)

#ifdef __cplusplus
}
#endif

#endif /* AMBULANCE_DEF_H_ */
