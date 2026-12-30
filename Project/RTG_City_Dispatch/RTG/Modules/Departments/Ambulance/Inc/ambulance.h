/**
 ******************************************************************************
 * @file           : ambulance.h
 * @brief          : Header for ambulance.c file.
 ******************************************************************************
 */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef AMBULANCE_H_
#define AMBULANCE_H_

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include <stdbool.h>
#include "udp_server_def.h"
#include "ambulance_def.h"

/* Exported defines ----------------------------------------------------------*/

/* Exported macros -----------------------------------------------------------*/

/* Exported types ------------------------------------------------------------*/

/* Exported constants --------------------------------------------------------*/

/* Exported variables --------------------------------------------------------*/

/* Exported functions prototypes ---------------------------------------------*/

/**
 * @brief  Initializes the Ambulance department module
 *         (counting semaphore, 3 severity queues, work queue, dept task, 3 workers).
 * @retval true if initialization succeeded, false otherwise.
 */
bool Ambulance_Init(void);

/**
 * @brief  Submits an event from Dispatcher into the Ambulance severity queue
 *         matching evt->severity and signals the department counting semaphore.
 * @param  evt: Pointer to the event packet to handle.
 * @retval true if enqueued successfully, false otherwise.
 */
bool Ambulance_SendEvent(const CityEvent_Packet_t *evt);

#ifdef __cplusplus
}
#endif

#endif /* AMBULANCE_H_ */
