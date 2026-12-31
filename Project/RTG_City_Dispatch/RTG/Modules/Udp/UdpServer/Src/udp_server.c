/**
 ******************************************************************************
 * @file           : udp_server.c
 * @brief          : Template entry point, statistics API, and packet helpers for UdpServer.
 ******************************************************************************
 */

/* Includes ------------------------------------------------------------------*/
#include "udp_server.h"
#include "udp_server_task.h"

/* Private defines -----------------------------------------------------------*/

/* Private macros ------------------------------------------------------------*/

/* Private typedef -----------------------------------------------------------*/

/* Private constants ---------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

/* Private function prototypes -----------------------------------------------*/

/* Private functions ---------------------------------------------------------*/

/* Exported functions --------------------------------------------------------*/
/**
 * @brief  Initializes the UDP Server module by creating UdpServer_Task.
 * @retval true if task creation succeeded, false on error or re-init.
 */
bool UdpServer_Init(void)
{
    static bool initialized = false;

    if (initialized != false)
    {
        return false;
    }

    if (UdpServer_Task_Init() == false)
    {
        return false;
    }

    initialized = true;
    return initialized;
}

/**
 * @brief  Copies UDP Server packet statistics inside a critical section so
 *         CLI stats printing always reads a consistent snapshot.
 * @param  out_stats: Destination structure (ignored if NULL).
 */
void UdpServer_GetStats(UdpServer_Stats_t *out_stats)
{
    /* TODO: Copy udp_server_stats inside taskENTER_CRITICAL() / taskEXIT_CRITICAL(). */
    (void)out_stats;
}

/**
 * @brief  Validates a raw UDP datagram against the 100-byte CityEvent layout.
 * @param  raw:     Pointer to received payload bytes.
 * @param  len:     Received payload length in bytes.
 * @param  out_evt: Destination CityEvent_Packet_t populated on success.
 * @retval CityEvent_Status_t indicating CITY_EVENT_OK or the specific error.
 */
CityEvent_Status_t UdpServer_ValidatePacket(const uint8_t *raw, uint16_t len, CityEvent_Packet_t *out_evt)
{
    /* TODO: Validate pointers, length == 100, dept 1..4, severity 1..3,
     *       all 9 padding words == 0xFFFF, and NUL-terminate address[79]. */
    (void)raw;
    (void)len;
    (void)out_evt;
    return CITY_EVENT_ERR_NULL;
}

/**
 * @brief  Maps a numeric department ID to its printable name for logs and CLI.
 * @param  dept: Department ID (1=Police, 2=Fire, 3=Ambulance, 4=Maintenance).
 * @retval Constant ASCII department name or "Unknown".
 */
const char *UdpServer_GetDeptName(uint8_t dept)
{
    /* TODO: Switch on CityEvent_Dept_t values and return display name. */
    (void)dept;
    return "Unknown";
}

/**
 * @brief  Maps a numeric severity ID to its printable name for logs and CLI.
 * @param  severity: Severity ID (1=Critical, 2=Warning, 3=Notice).
 * @retval Constant ASCII severity name or "Unknown".
 */
const char *UdpServer_GetSeverityName(uint8_t severity)
{
    /* TODO: Switch on CityEvent_Severity_t values and return display name. */
    (void)severity;
    return "Unknown";
}
