/**
 ******************************************************************************
 * @file           : dispatcher_queues.c
 * @brief          : Template FreeRTOS input queue for the Dispatcher module.
 ******************************************************************************
 */

/* Includes ------------------------------------------------------------------*/
#include "dispatcher_queues.h"
#include "dispatcher_def.h"
#include "udp_server_def.h"

/* Private defines -----------------------------------------------------------*/

/* Private macros ------------------------------------------------------------*/

/* Private typedef -----------------------------------------------------------*/

/* Private constants ---------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

/* Private function prototypes -----------------------------------------------*/

/* Private functions ---------------------------------------------------------*/

/* Exported functions --------------------------------------------------------*/

static QueueHandle_t dispatcher_rx_queue_handle = NULL;

bool Dispatcher_Queue_Init(void)
{
    /* TODO: Create dispatcher_rx_queue_handle with DISPATCHER_RX_QUEUE_LEN
     *       slots of sizeof(CityEvent_Packet_t). */
    return false;
}

QueueHandle_t Dispatcher_Queue_GetHandle(void)
{
    return dispatcher_rx_queue_handle;
}

