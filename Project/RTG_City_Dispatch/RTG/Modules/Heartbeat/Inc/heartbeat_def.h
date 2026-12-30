/**
 ******************************************************************************
 * @file           : heartbeat_def.h
 * @brief          : Configuration constants for the Heartbeat LED module.
 ******************************************************************************
 */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef HEARTBEAT_DEF_H_
#define HEARTBEAT_DEF_H_

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/

/* Exported defines ----------------------------------------------------------*/

/* Exported macros -----------------------------------------------------------*/

/* Exported types ------------------------------------------------------------*/

/* Exported constants --------------------------------------------------------*/

/* Exported variables --------------------------------------------------------*/

/* Exported functions prototypes ---------------------------------------------*/

#define HEARTBEAT_PERIOD_MS          (500U)
#define HEARTBEAT_TASK_NAME          "HeartbeatTask"
#define HEARTBEAT_TASK_STACK_WORDS   (128U)
#define HEARTBEAT_TASK_PRIORITY      (1U)

#ifdef __cplusplus
}
#endif

#endif /* HEARTBEAT_DEF_H_ */
