/**
 ******************************************************************************
 * @file           : dispatcher.h
 * @brief          : Header for dispatcher.c file.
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
 * @brief  Initializes the Dispatcher module (input queue and routing task).
 * @retval true if initialization succeeded, false otherwise.
 */
bool Dispatcher_Init(void);

/**
 * @brief  Enqueues a validated event from UdpServer into the Dispatcher queue.
 * @param  evt: Pointer to a validated CityEvent_Packet_t.
 * @retval true if queued successfully, false if invalid or queue is full.
 */
bool Dispatcher_SubmitEvent(const CityEvent_Packet_t *evt);

/**
 * @brief  Copies the current City Log counters snapshot.
 * @param  out_stats: Destination statistics structure.
 */
void Dispatcher_GetStats(Dispatcher_Stats_t *out_stats);

#ifdef __cplusplus
}
#endif

#endif /* DISPATCHER_H_ */
