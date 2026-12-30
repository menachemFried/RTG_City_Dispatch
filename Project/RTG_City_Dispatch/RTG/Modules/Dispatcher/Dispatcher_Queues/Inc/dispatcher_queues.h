/**
 ******************************************************************************
 * @file           : dispatcher_queues.h
 * @brief          : Header for dispatcher_queues.c file.
 ******************************************************************************
 */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef DISPATCHER_QUEUES_H_
#define DISPATCHER_QUEUES_H_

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
 * @brief  Creates the single Dispatcher input queue (UdpServer -> Dispatcher).
 * @retval true if queue creation succeeded, false otherwise.
 */
bool Dispatcher_Queue_Init(void);

/**
 * @brief  Returns the handle of the Dispatcher input queue.
 * @retval QueueHandle_t, or NULL if uninitialized.
 */
QueueHandle_t Dispatcher_Queue_GetHandle(void);

#ifdef __cplusplus
}
#endif

#endif /* DISPATCHER_QUEUES_H_ */
