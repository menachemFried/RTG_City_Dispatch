/**
 ******************************************************************************
 * @file           : dispatcher_def.h
 * @brief          : Configuration constants and City Log statistics types for Dispatcher.
 ******************************************************************************
 */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef DISPATCHER_DEF_H_
#define DISPATCHER_DEF_H_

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

#define DISPATCHER_RX_QUEUE_LEN       (16U)
#define DISPATCHER_TASK_NAME          "DispatcherTask"
#define DISPATCHER_TASK_STACK_WORDS   (512U)
#define DISPATCHER_TASK_PRIORITY      (3U)

typedef struct
{
    uint32_t dispatched_per_dept[CITY_EVENT_DEPT_COUNT];
    uint32_t dropped_per_dept[CITY_EVENT_DEPT_COUNT];
    uint32_t dropped_rx_count;
} Dispatcher_Stats_t;

#ifdef __cplusplus
}
#endif

#endif /* DISPATCHER_DEF_H_ */
