/**
 ******************************************************************************
 * @file           : dispatcher.c
 * @brief          : Template entry point and City Log ownership for the Dispatcher module.
 ******************************************************************************
 */

/* Includes ------------------------------------------------------------------*/
#include <stddef.h>
#include "dispatcher.h"
#include "dispatcher_queues.h"
#include "dispatcher_tasks.h"

/* Private defines -----------------------------------------------------------*/

/* Private macros ------------------------------------------------------------*/

/* Private typedef -----------------------------------------------------------*/

/* Private constants ---------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

/* Private function prototypes -----------------------------------------------*/

/* Private functions ---------------------------------------------------------*/

/* Exported functions --------------------------------------------------------*/

static Dispatcher_Stats_t dispatcher_stats = {0};

bool Dispatcher_Init(void)
{
    /* TODO: Init order: Queue -> Task. */
    return false;
}

bool Dispatcher_SubmitEvent(const CityEvent_Packet_t *evt)
{
    /* TODO: Enqueue evt into Dispatcher_Queue_GetHandle() (from UdpServer). */
    (void)evt;
    return false;
}

void Dispatcher_GetStats(Dispatcher_Stats_t *out_stats)
{
    /* TODO: Copy dispatcher_stats safely (critical section). */
    if (out_stats != NULL)
    {
        *out_stats = dispatcher_stats;
    }
}

