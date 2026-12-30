/**
 ******************************************************************************
 * @file           : maintenance_out_queue.h
 * @brief          : Shared Out work queue feeding the 3 Maintenance worker tasks.
 ******************************************************************************
 */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef MAINTENANCE_OUT_QUEUE_H_
#define MAINTENANCE_OUT_QUEUE_H_

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include <stdbool.h>
#include "FreeRTOS.h"
#include "queue.h"

/* Exported defines ----------------------------------------------------------*/

/* Exported macros -----------------------------------------------------------*/

/* Exported types ------------------------------------------------------------*/

/* Exported constants --------------------------------------------------------*/

/* Exported variables --------------------------------------------------------*/

/* Exported functions prototypes ---------------------------------------------*/
/**
 * @brief  Creates the single Maintenance Out work queue shared by all 3 worker tasks.
 * @retval true if allocated successfully, false on heap exhaustion or re-init.
 */
bool Maintenance_OutQueue_Init(void);

/**
 * @brief  Returns the handle of the shared Maintenance Out work queue.
 * @retval QueueHandle_t instance, or NULL if uninitialized.
 */
QueueHandle_t Maintenance_OutQueue_GetHandle(void);

#ifdef __cplusplus
}
#endif

#endif /* MAINTENANCE_OUT_QUEUE_H_ */
