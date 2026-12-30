/**
 ******************************************************************************
 * @file           : udp_server_tasks.c
 * @brief          : Template FreeRTOS task for receiving CityEvent packets over LwIP UDP.
 ******************************************************************************
 */

/* Includes ------------------------------------------------------------------*/
#include "udp_server_tasks.h"
#include "udp_server_def.h"

/* Private defines -----------------------------------------------------------*/

/* Private macros ------------------------------------------------------------*/

/* Private typedef -----------------------------------------------------------*/

/* Private constants ---------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

/* Private function prototypes -----------------------------------------------*/

/* Private functions ---------------------------------------------------------*/

/* Exported functions --------------------------------------------------------*/

bool UdpServer_Task_Init(void)
{
    /* TODO: Call xTaskCreate(UdpServer_Task, ...). */
    return false;
}

void UdpServer_Task(void *argument)
{
    /* TODO: Initialize LwIP (MX_LWIP_Init), bind Netconn UDP port 7,
     *       validate incoming packets via CityEvent_Validate(),
     *       and submit valid events to Dispatcher_SubmitEvent(). */
    (void)argument;
    for (;;)
    {
    }
}

