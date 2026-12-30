/**
 ******************************************************************************
 * @file           : dispatcher_queue.c
 * @brief          : Template single FreeRTOS input queue for the Dispatcher module.
 ******************************************************************************
 */

/* Includes ------------------------------------------------------------------*/
#include "dispatcher_queue.h"
#include <stddef.h>

/* Private defines -----------------------------------------------------------*/

/* Private macros ------------------------------------------------------------*/

/* Private typedef -----------------------------------------------------------*/

/* Private constants ---------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

/* Private function prototypes -----------------------------------------------*/

/* Private functions ---------------------------------------------------------*/

/* Exported functions --------------------------------------------------------*/
/**
 * @brief  Allocates the Dispatcher In FIFO queue storing CityEvent_Packet_t items.
 * @retval true if allocated successfully, false on error or re-init.
 */
bool Dispatcher_Queue_Init(void)
{
    /* TODO: Guard double init, call xQueueCreate(DISPATCHER_RX_QUEUE_LEN, sizeof(CityEvent_Packet_t))
     *       + configASSERT. */
    return false;
}

/**
 * @brief  Returns the Dispatcher In queue handle.
 * @retval QueueHandle_t instance, or NULL if uninitialized.
 */
QueueHandle_t Dispatcher_Queue_GetHandle(void)
{
    /* TODO: Return static dispatcher_rx_queue_handle. */
    return NULL;
}
