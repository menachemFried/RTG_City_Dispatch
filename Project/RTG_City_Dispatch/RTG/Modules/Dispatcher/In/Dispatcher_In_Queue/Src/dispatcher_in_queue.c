/**
 ******************************************************************************
 * @file           : dispatcher_in_queue.c
 * @brief          : Template single FreeRTOS input queue for the Dispatcher module.
 ******************************************************************************
 */

/* Includes ------------------------------------------------------------------*/
#include "dispatcher_in_queue.h"
#include <stddef.h>
#include "dispatcher_def.h"

/* Private defines -----------------------------------------------------------*/

/* Private macros ------------------------------------------------------------*/

/* Private typedef -----------------------------------------------------------*/

/* Private constants ---------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/
static QueueHandle_t dispatcher_rx_queue_handle = NULL;

/* Private function prototypes -----------------------------------------------*/

/* Private functions ---------------------------------------------------------*/

/* Exported functions --------------------------------------------------------*/
/**
 * @brief  Allocates the Dispatcher In FIFO queue storing CityEvent_Packet_t items.
 * @retval true if allocated successfully, false on error or re-init.
 */
bool Dispatcher_InQueue_Init(void)
{
    static bool initialized = false;

    if (initialized != false)
    {
        return false;
    }

    dispatcher_rx_queue_handle = xQueueCreate(DISPATCHER_RX_QUEUE_LEN, sizeof(CityEvent_Packet_t));
    configASSERT(dispatcher_rx_queue_handle != NULL);

    if (dispatcher_rx_queue_handle == NULL)
    {
        return false;
    }

    initialized = true;
    return initialized;
}

/**
 * @brief  Returns the Dispatcher In queue handle.
 * @retval QueueHandle_t instance, or NULL if uninitialized.
 */
QueueHandle_t Dispatcher_InQueue_GetHandle(void)
{
    return dispatcher_rx_queue_handle;
}
