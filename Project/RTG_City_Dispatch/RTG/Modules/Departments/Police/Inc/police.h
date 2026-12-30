/**
 ******************************************************************************
 * @file           : police.h
 * @brief          : Header for police.c file.
 ******************************************************************************
 */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef POLICE_H_
#define POLICE_H_

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include <stdbool.h>
#include "udp_server_def.h"
#include "police_def.h"

/* Exported defines ----------------------------------------------------------*/

/* Exported macros -----------------------------------------------------------*/

/* Exported types ------------------------------------------------------------*/

/* Exported constants --------------------------------------------------------*/

/* Exported variables --------------------------------------------------------*/

/* Exported functions prototypes ---------------------------------------------*/

/**
 * @brief  Initializes the Police department module
 *         (counting semaphore, 3 severity queues, work queue, dept task, 3 workers).
 * @retval true if initialization succeeded, false otherwise.
 */
bool Police_Init(void);

/**
 * @brief  Submits an event from Dispatcher into the Police severity queue
 *         matching evt->severity and signals the department counting semaphore.
 * @param  evt: Pointer to the event packet to handle.
 * @retval true if enqueued successfully, false otherwise.
 */
bool Police_SendEvent(const CityEvent_Packet_t *evt);

#ifdef __cplusplus
}
#endif

#endif /* POLICE_H_ */
