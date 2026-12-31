/**
 ******************************************************************************
 * @file           : udp_server_task.c
 * @brief          : Template FreeRTOS task initializing LwIP and receiving UDP port 7 packets.
 ******************************************************************************
 */

/* Includes ------------------------------------------------------------------*/
#include "udp_server_task.h"
#include "FreeRTOS.h"
#include "task.h"
#include "lwip.h"
#include "rtg_main.h"
#include "udp_server_def.h"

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
    static bool initialized = false;

    if (initialized != false)
    {
        return false;
    }

    BaseType_t task_created = xTaskCreate(
        UdpServer_Task,
        UDP_SERVER_TASK_NAME,
        UDP_SERVER_TASK_STACK_WORDS,
        NULL,
        UDP_SERVER_TASK_PRIORITY,
        NULL);

    configASSERT(task_created == pdPASS);

    if (task_created != pdPASS)
    {
        return false;
    }

    initialized = true;
    return initialized;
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
    (void)argument;

    /* Initialize LwIP in task context so TIM6 / HAL_Delay() run with BASEPRI unmasked */
    MX_LWIP_Init();

    RTG_PRINTF("FreeRTOS heap free (after LwIP): %u B (min ever: %u B)\r\n",
               (unsigned int)xPortGetFreeHeapSize(),
               (unsigned int)xPortGetMinimumEverFreeHeapSize());

    /* TODO:
     * 2. Bind NETCONN_UDP socket on IP_ADDR_ANY, UDP_SERVER_PORT (7).
     * 3. Loop on netconn_recv(): validate packet, update stats, submit to
     *    Dispatcher_SubmitEvent(), and always netbuf_delete(buf).
     */
    while (1)
    {
        vTaskDelay(pdMS_TO_TICKS(10U));
    }
}
