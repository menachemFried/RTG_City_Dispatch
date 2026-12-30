/**
 ******************************************************************************
 * @file           : heartbeat.h
 * @brief          : Header for heartbeat.c file.
 ******************************************************************************
 */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef HEARTBEAT_H_
#define HEARTBEAT_H_

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include <stdbool.h>
#include "heartbeat_def.h"

/* Exported defines ----------------------------------------------------------*/

/* Exported macros -----------------------------------------------------------*/

/* Exported types ------------------------------------------------------------*/

/* Exported constants --------------------------------------------------------*/

/* Exported variables --------------------------------------------------------*/

/* Exported functions prototypes ---------------------------------------------*/

/**
 * @brief  Initializes the Heartbeat LED task.
 * @retval true if initialization succeeded, false otherwise.
 */
bool Heartbeat_Init(void);

#ifdef __cplusplus
}
#endif

#endif /* HEARTBEAT_H_ */
