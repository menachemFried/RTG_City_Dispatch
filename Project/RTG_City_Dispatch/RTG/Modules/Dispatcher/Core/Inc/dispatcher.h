/**
 ******************************************************************************
 * @file           : dispatcher.h
 * @brief          : Public API header for the Dispatcher module.
 ******************************************************************************
 */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef DISPATCHER_H_
#define DISPATCHER_H_

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include <stdbool.h>
#include "udp_server_def.h"
#include "dispatcher_def.h"

/* Exported defines ----------------------------------------------------------*/

/* Exported macros -----------------------------------------------------------*/

/* Exported types ------------------------------------------------------------*/

/* Exported constants --------------------------------------------------------*/

/* Exported variables --------------------------------------------------------*/

/* Exported functions prototypes ---------------------------------------------*/
/**
 * @brief  Initializes Dispatcher resources in dependency order:
 *         In queue -> Core Dispatcher task.
 * @retval true if initialization succeeded, false on error or re-init.
 */
bool Dispatcher_Init(void);

/**
 * @brief  Submits a validated event from UdpServer into the Dispatcher In queue.
 * @param  evt: Pointer to a validated CityEvent_Packet_t (must not be NULL).
 * @retval true if enqueued successfully, false if invalid or queue is full.
 */
bool Dispatcher_SubmitEvent(const CityEvent_Packet_t *evt);

/**
 * @brief  Copies the current City Log statistics snapshot atomically.
 * @param  out_stats: Destination Dispatcher_Stats_t pointer (ignored if NULL).
 */
void Dispatcher_GetStats(Dispatcher_Stats_t *out_stats);

#ifdef __cplusplus
}
#endif

#endif /* DISPATCHER_H_ */
