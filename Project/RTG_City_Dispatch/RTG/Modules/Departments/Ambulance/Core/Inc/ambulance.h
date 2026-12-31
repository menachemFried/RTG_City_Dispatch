/**
 ******************************************************************************
 * @file           : ambulance.h
 * @brief          : Public API header for the Ambulance department module.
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
 * @brief  Initializes all Ambulance module resources in dependency order:
 *         In counting semaphores -> In severity queues -> Out work queue ->
 *         Core department task -> Out worker pool tasks.
 * @retval true if all resources initialized successfully, false on error or re-init.
 */
bool Ambulance_Init(void);

/**
 * @brief  Submits an event routed by Dispatcher into the Ambulance In queue
 *         matching evt->severity and signals the In events counting semaphore.
 * @param  evt: Pointer to a validated CityEvent_Packet_t (must not be NULL).
 * @retval true if enqueued and signaled successfully, false on invalid arg or full queue.
 */
bool Ambulance_SendEvent(const CityEvent_Packet_t *evt);

#ifdef __cplusplus
}
#endif

#endif /* AMBULANCE_H_ */
