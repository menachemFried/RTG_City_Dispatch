/**
 ******************************************************************************
 * @file           : udp_server.h
 * @brief          : Header for udp_server.c file.
 ******************************************************************************
 */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef UDP_SERVER_H_
#define UDP_SERVER_H_

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include <stdbool.h>
#include "udp_server_def.h"

/* Exported defines ----------------------------------------------------------*/

/* Exported macros -----------------------------------------------------------*/

/* Exported types ------------------------------------------------------------*/

/* Exported constants --------------------------------------------------------*/

/* Exported variables --------------------------------------------------------*/

/* Exported functions prototypes ---------------------------------------------*/

/**
 * @brief  Initializes the UDP Server module (LwIP stack + server task).
 * @retval true if initialization succeeded, false otherwise.
 */
bool UdpServer_Init(void);

/**
 * @brief  Copies the current UDP Server packet statistics snapshot.
 * @param  out_stats: Destination statistics structure.
 */
void UdpServer_GetStats(UdpServer_Stats_t *out_stats);

#ifdef __cplusplus
}
#endif

#endif /* UDP_SERVER_H_ */
