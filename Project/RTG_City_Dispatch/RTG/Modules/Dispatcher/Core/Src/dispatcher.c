/**
 ******************************************************************************
 * @file           : dispatcher.c
 * @brief          : Template entry point and City Log ownership for the Dispatcher module.
 ******************************************************************************
 */

/* Includes ------------------------------------------------------------------*/
#include "dispatcher.h"
#include "dispatcher_in_queue.h"
#include "dispatcher_task.h"

/* Private defines -----------------------------------------------------------*/

/* Private macros ------------------------------------------------------------*/

/* Private typedef -----------------------------------------------------------*/

/* Private constants ---------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

/* Private function prototypes -----------------------------------------------*/

/* Private functions ---------------------------------------------------------*/

/* Exported functions --------------------------------------------------------*/
/**
 * @brief  Initializes Dispatcher resources in order:
 *         1. Dispatcher_InQueue_Init()
 *         2. Dispatcher_Task_Init()
 * @retval true if every step succeeded, false on error or re-init.
 */
bool Dispatcher_Init(void)
{
    static bool initialized = false;

    if (initialized != false)
    {
        return false;
    }

    if (Dispatcher_InQueue_Init() == false)
    {
        return false;
    }

    if (Dispatcher_Task_Init() == false)
    {
        return false;
    }

    initialized = true;
    return initialized;
}

/**
 * @brief  Enqueues a validated event packet from UdpServer into Dispatcher's
 *         input queue. Updates dropped_rx_count when the queue is full.
 * @param  evt: Pointer to the validated CityEvent_Packet_t (must not be NULL).
 * @retval true if enqueued successfully, false otherwise.
 */
bool Dispatcher_SubmitEvent(const CityEvent_Packet_t *evt)
{
    /* TODO: Validate evt != NULL, push to Dispatcher_InQueue_GetHandle(),
     *       and increment dropped_rx_count on failure. */
    (void)evt;
    return false;
}

/**
 * @brief  Reads a consistent snapshot of Dispatcher City Log counters inside
 *         a critical section so CLI stats printing never observes torn updates.
 * @param  out_stats: Destination structure (ignored if NULL).
 */
void Dispatcher_GetStats(Dispatcher_Stats_t *out_stats)
{
    /* TODO: Copy dispatcher_stats inside taskENTER_CRITICAL() / taskEXIT_CRITICAL(). */
    (void)out_stats;
}
