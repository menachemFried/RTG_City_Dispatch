/**
 ******************************************************************************
 * @file           : udp_server_tasks.c
 * @brief          : Template FreeRTOS task initializing LwIP and receiving UDP port 7 packets.
 ******************************************************************************
 */

/* Includes ------------------------------------------------------------------*/
#include "udp_server_tasks.h"

/* Private defines -----------------------------------------------------------*/

/* Private macros ------------------------------------------------------------*/

/* Private typedef -----------------------------------------------------------*/

/* Private constants ---------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

/* Private function prototypes -----------------------------------------------*/

/* Private functions ---------------------------------------------------------*/

/* Exported functions --------------------------------------------------------*/
/**
 * @brief  Creates the FreeRTOS UdpServer_Task instance.
 * @retval true if xTaskCreate returned pdPASS, false on error or re-init.
 */
bool UdpServer_Task_Init(void)
{
    /* TODO: Guard double init and call xTaskCreate(UdpServer_Task, ...). */
    return false;
}

/**
 * @brief  Initializes LwIP (MX_LWIP_Init), opens a Netconn UDP socket bound to
 *         UDP_SERVER_PORT (7), validates every incoming 100-byte datagram via
 *         UdpServer_ValidatePacket(), updates UdpServer stats, and forwards
 *         valid events to Dispatcher_SubmitEvent().
 * @param  argument: Optional FreeRTOS task parameter (unused).
 */
void UdpServer_Task(void *argument)
{
    /* TODO:
     * 1. Call MX_LWIP_Init() once inside task context.
     * 2. Bind NETCONN_UDP socket on IP_ADDR_ANY, UDP_SERVER_PORT (7).
     * 3. Loop on netconn_recv(): validate packet, update stats, submit to
     *    Dispatcher_SubmitEvent(), and always netbuf_delete(buf).
     */
    (void)argument;
    for (;;)
    {
    }
}
