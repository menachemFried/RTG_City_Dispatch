/**
 ******************************************************************************
 * @file           : maintenance_in_queues.c
 * @brief          : Template severity-prioritized input queues between Dispatcher and Maintenance.
 ******************************************************************************
 */

/* Includes ------------------------------------------------------------------*/
#include "maintenance_in_queues.h"
#include <stddef.h>
#include "maintenance_def.h"

/* Private defines -----------------------------------------------------------*/

/* Private macros ------------------------------------------------------------*/

/* Private typedef -----------------------------------------------------------*/

/* Private constants ---------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/
static QueueHandle_t maintenance_in_queue_handles[CITY_EVENT_SEV_COUNT] = {NULL};

/* Private function prototypes -----------------------------------------------*/

/* Private functions ---------------------------------------------------------*/

/* Exported functions --------------------------------------------------------*/
/**
 * @brief  Allocates the 3 severity queues (index 0 = Critical, 1 = Warning, 2 = Notice)
 *         holding CityEvent_Packet_t structs passed by copy from Dispatcher.
 * @retval true if all 3 queues succeeded, false on heap exhaustion or re-init.
 */
bool Maintenance_InQueues_Init(void)
{
    static bool initialized = false;
    static const UBaseType_t queue_lens[CITY_EVENT_SEV_COUNT] =
    {
        MAINTENANCE_CRIT_QUEUE_LEN,
        MAINTENANCE_WARN_QUEUE_LEN,
        MAINTENANCE_NOTICE_QUEUE_LEN
    };

    if (initialized != false)
    {
        return false;
    }

    for (uint32_t i = 0U; i < CITY_EVENT_SEV_COUNT; i++)
    {
        maintenance_in_queue_handles[i] = xQueueCreate(queue_lens[i], sizeof(CityEvent_Packet_t));
        configASSERT(maintenance_in_queue_handles[i] != NULL);

        if (maintenance_in_queue_handles[i] == NULL)
        {
            return false;
        }
    }

    initialized = true;
    return initialized;
}

/**
 * @brief  Maps severity enum (1..3) to its corresponding Maintenance In queue handle (0..2).
 * @param  severity: CityEvent_Severity_t value (1=Critical, 2=Warning, 3=Notice).
 * @retval QueueHandle_t instance, or NULL if invalid or uninitialized.
 */
QueueHandle_t Maintenance_InQueue_GetHandle(CityEvent_Severity_t severity)
{
    if ((severity < CITY_EVENT_SEV_CRITICAL) || (severity > CITY_EVENT_SEV_NOTICE))
    {
        return NULL;
    }

    return maintenance_in_queue_handles[(uint32_t)severity - 1U];
}
