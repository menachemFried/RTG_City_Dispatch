/**
 ******************************************************************************
 * @file           : fire.h
 * @brief          : Public API header for the Fire department module.
 ******************************************************************************
 */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef FIRE_H_
#define FIRE_H_

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include <stdbool.h>
#include "udp_server_def.h"
#include "fire_def.h"

/* Exported defines ----------------------------------------------------------*/

/* Exported macros -----------------------------------------------------------*/

/* Exported types ------------------------------------------------------------*/

/* Exported constants --------------------------------------------------------*/

/* Exported variables --------------------------------------------------------*/

/* Exported functions prototypes ---------------------------------------------*/
/**
 * @brief  Initializes all Fire module resources in dependency order:
 *         In counting semaphores -> In severity queues -> Out work queue ->
 *         Core department task -> Out worker pool tasks.
 * @retval true if all resources initialized successfully, false on error or re-init.
 */
bool Fire_Init(void);

/**
 * @brief  Submits an event routed by Dispatcher into the Fire In queue
 *         matching evt->severity and signals the In events counting semaphore.
 * @param  evt: Pointer to a validated CityEvent_Packet_t (must not be NULL).
 * @retval true if enqueued and signaled successfully, false on invalid arg or full queue.
 */
bool Fire_SendEvent(const CityEvent_Packet_t *evt);

#ifdef __cplusplus
}
#endif

#endif /* FIRE_H_ */
