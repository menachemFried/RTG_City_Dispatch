/**
 ******************************************************************************
 * @file           : udp_server.h
 * @brief          : Public API header for the UDP Server module and 100-byte event packet helpers.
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
#include <stdint.h>
#include "udp_server_def.h"

/* Exported defines ----------------------------------------------------------*/

/* Exported macros -----------------------------------------------------------*/

/* Exported types ------------------------------------------------------------*/

/* Exported constants --------------------------------------------------------*/

/* Exported variables --------------------------------------------------------*/

/* Exported functions prototypes ---------------------------------------------*/
/**
 * @brief  Initializes the UDP Server module by spawning UdpServer_Task
 *         (which initializes LwIP and binds Netconn UDP on port 7).
 * @retval true if initialization succeeded, false on error or re-init.
 */
bool UdpServer_Init(void);

/**
 * @brief  Copies the current UDP Server packet statistics snapshot atomically.
 * @param  out_stats: Destination UdpServer_Stats_t pointer (ignored if NULL).
 */
void UdpServer_GetStats(UdpServer_Stats_t *out_stats);

/**
 * @brief  Validates raw incoming bytes as a 100-byte CityEvent_Packet_t.
 *         Checks non-NULL pointers, exact length == 100, department in 1..4,
 *         severity in 1..3, all 9 padding words == 0xFFFF, and NUL-terminates address.
 * @param  raw:     Pointer to received UDP payload bytes.
 * @param  len:     Received payload length in bytes.
 * @param  out_evt: Destination packet structure populated on CITY_EVENT_OK.
 * @retval CityEvent_Status_t validation result code.
 */
CityEvent_Status_t UdpServer_ValidatePacket(const uint8_t *raw, uint16_t len, CityEvent_Packet_t *out_evt);

/**
 * @brief  Returns a human-readable string for a department identifier (1..4).
 * @param  dept: Department ID byte from CityEvent_Packet_t.
 * @retval Constant ASCII string ("Police", "Fire", "Ambulance", "Maintenance", or "Unknown").
 */
const char *UdpServer_GetDeptName(uint8_t dept);

/**
 * @brief  Returns a human-readable string for a severity identifier (1..3).
 * @param  severity: Severity ID byte from CityEvent_Packet_t.
 * @retval Constant ASCII string ("Critical", "Warning", "Notice", or "Unknown").
 */
const char *UdpServer_GetSeverityName(uint8_t severity);

#ifdef __cplusplus
}
#endif

#endif /* UDP_SERVER_H_ */
