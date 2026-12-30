/**
 ******************************************************************************
 * @file           : ambulance_out_queue.h
 * @brief          : Shared Out work queue feeding the 3 Ambulance worker tasks.
 ******************************************************************************
 */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef AMBULANCE_OUT_QUEUE_H_
#define AMBULANCE_OUT_QUEUE_H_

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
 * @brief  Creates the single Ambulance Out work queue shared by all 3 worker tasks.
 * @retval true if allocated successfully, false on heap exhaustion or re-init.
 */
bool Ambulance_OutQueue_Init(void);

/**
 * @brief  Returns the handle of the shared Ambulance Out work queue.
 * @retval QueueHandle_t instance, or NULL if uninitialized.
 */
QueueHandle_t Ambulance_OutQueue_GetHandle(void);

#ifdef __cplusplus
}
#endif

#endif /* AMBULANCE_OUT_QUEUE_H_ */
