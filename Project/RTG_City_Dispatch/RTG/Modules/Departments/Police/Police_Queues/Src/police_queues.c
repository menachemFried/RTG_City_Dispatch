/**
 ******************************************************************************
 * @file           : police_queues.c
 * @brief          : Template FreeRTOS queues (3 severity + 1 work) for the Police department.
 ******************************************************************************
 */

/* Includes ------------------------------------------------------------------*/
#include "police_queues.h"
#include "police_def.h"

/* Private defines -----------------------------------------------------------*/

/* Private macros ------------------------------------------------------------*/

/* Private typedef -----------------------------------------------------------*/

/* Private constants ---------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

/* Private function prototypes -----------------------------------------------*/

/* Private functions ---------------------------------------------------------*/

/* Exported functions --------------------------------------------------------*/

static QueueHandle_t police_sev_queue_handles[CITY_EVENT_SEV_COUNT] = {NULL};
static QueueHandle_t police_work_queue_handle = NULL;

bool Police_Queues_Init(void)
{
    /* TODO: Create 3 severity queues (Critical, Warning, Notice) with POLICE_SEV_QUEUE_LEN
     *       and 1 work queue with POLICE_WORK_QUEUE_LEN for CityEvent_Packet_t. */
    return false;
}

QueueHandle_t Police_SevQueue_GetHandle(CityEvent_Severity_t severity)
{
    /* TODO: Map severity (1..3) -> index (0..2) with bounds check. */
    (void)severity;
    return police_sev_queue_handles[0];
}

QueueHandle_t Police_WorkQueue_GetHandle(void)
{
    return police_work_queue_handle;
}

