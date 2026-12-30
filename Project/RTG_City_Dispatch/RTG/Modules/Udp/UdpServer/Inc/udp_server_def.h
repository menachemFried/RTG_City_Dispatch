/**
 ******************************************************************************
 * @file           : udp_server_def.h
 * @brief          : Configuration constants, 100-byte event packet layout,
 *                   and statistics types for the UDP Server module.
 ******************************************************************************
 */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef UDP_SERVER_DEF_H_
#define UDP_SERVER_DEF_H_

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include <stdint.h>

/* Exported defines ----------------------------------------------------------*/
#define UDP_SERVER_PORT              (7U)
#define UDP_SERVER_TASK_NAME         "UdpServerTask"
#define UDP_SERVER_TASK_STACK_WORDS  (512U)
#define UDP_SERVER_TASK_PRIORITY     (3U)

/* 100-byte City Dispatch event packet layout */
#define CITY_EVENT_PACKET_SIZE       (100U)
#define CITY_EVENT_ADDRESS_LEN       (80U)
#define CITY_EVENT_PADDING_WORDS     (9U)
#define CITY_EVENT_PADDING_VALUE     (0xFFFFU)

/* Exported macros -----------------------------------------------------------*/

/* Exported types ------------------------------------------------------------*/
typedef enum
{
    CITY_EVENT_DEPT_POLICE      = 1U,
    CITY_EVENT_DEPT_FIRE        = 2U,
    CITY_EVENT_DEPT_AMBULANCE   = 3U,
    CITY_EVENT_DEPT_MAINTENANCE = 4U,
    CITY_EVENT_DEPT_COUNT       = 4U
} CityEvent_Dept_t;

typedef enum
{
    CITY_EVENT_SEV_CRITICAL = 1U,
    CITY_EVENT_SEV_WARNING  = 2U,
    CITY_EVENT_SEV_NOTICE   = 3U,
    CITY_EVENT_SEV_COUNT    = 3U
} CityEvent_Severity_t;

typedef enum
{
    CITY_EVENT_OK = 0U,
    CITY_EVENT_ERR_NULL,
    CITY_EVENT_ERR_SIZE,
    CITY_EVENT_ERR_DEPT,
    CITY_EVENT_ERR_SEVERITY,
    CITY_EVENT_ERR_PADDING
} CityEvent_Status_t;

typedef struct __attribute__((packed))
{
    uint8_t  department;                        /* Byte 0: CityEvent_Dept_t (1..4) */
    uint8_t  severity;                          /* Byte 1: CityEvent_Severity_t (1..3) */
    char     address[CITY_EVENT_ADDRESS_LEN];   /* Bytes 2..81: ASCII event location */
    uint16_t padding[CITY_EVENT_PADDING_WORDS]; /* Bytes 82..99: fixed 0xFFFF words */
} CityEvent_Packet_t;

_Static_assert(sizeof(CityEvent_Packet_t) == CITY_EVENT_PACKET_SIZE,
               "CityEvent_Packet_t must be exactly 100 bytes");

typedef struct
{
    uint32_t rx_valid_count;
    uint32_t rx_invalid_count;
    uint32_t rx_dropped_count;
} UdpServer_Stats_t;

/* Exported constants --------------------------------------------------------*/

/* Exported variables --------------------------------------------------------*/

/* Exported functions prototypes ---------------------------------------------*/

#ifdef __cplusplus
}
#endif

#endif /* UDP_SERVER_DEF_H_ */
