/**
 ******************************************************************************
 * @file           : udp_server.c
 * @brief          : Template entry point and statistics ownership for the UDP Server module.
 ******************************************************************************
 */

/* Includes ------------------------------------------------------------------*/
#include <stddef.h>
#include "udp_server.h"
#include "udp_server_tasks.h"

/* Private defines -----------------------------------------------------------*/

/* Private macros ------------------------------------------------------------*/

/* Private typedef -----------------------------------------------------------*/

/* Private constants ---------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

/* Private function prototypes -----------------------------------------------*/

/* Private functions ---------------------------------------------------------*/

/* Exported functions --------------------------------------------------------*/

static UdpServer_Stats_t udp_server_stats = {0};

bool UdpServer_Init(void)
{
    /* TODO: Start UDP server task (which initializes LwIP and binds port 7). */
    return UdpServer_Task_Init();
}

void UdpServer_GetStats(UdpServer_Stats_t *out_stats)
{
    /* TODO: Copy udp_server_stats safely (critical section). */
    if (out_stats != NULL)
    {
        *out_stats = udp_server_stats;
    }
}

