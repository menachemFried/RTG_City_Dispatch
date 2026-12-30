/**
 ******************************************************************************
 * @file           : ambulance_queues.c
 * @brief          : Template FreeRTOS queues (3 severity + 1 work) for the Ambulance department.
 ******************************************************************************
 */

/* Includes ------------------------------------------------------------------*/
#include "ambulance_queues.h"
#include "ambulance_def.h"

/* Private defines -----------------------------------------------------------*/

/* Private macros ------------------------------------------------------------*/

/* Private typedef -----------------------------------------------------------*/

/* Private constants ---------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

/* Private function prototypes -----------------------------------------------*/

/* Private functions ---------------------------------------------------------*/

/* Exported functions --------------------------------------------------------*/

static QueueHandle_t ambulance_sev_queue_handles[CITY_EVENT_SEV_COUNT] = {NULL};
static QueueHandle_t ambulance_work_queue_handle = NULL;

bool Ambulance_Queues_Init(void)
{
    /* TODO: Create 3 severity queues (Critical, Warning, Notice) with AMBULANCE_SEV_QUEUE_LEN
     *       and 1 work queue with AMBULANCE_WORK_QUEUE_LEN for CityEvent_Packet_t. */
    return false;
}

QueueHandle_t Ambulance_SevQueue_GetHandle(CityEvent_Severity_t severity)
{
    /* TODO: Map severity (1..3) -> index (0..2) with bounds check. */
    (void)severity;
    return ambulance_sev_queue_handles[0];
}

QueueHandle_t Ambulance_WorkQueue_GetHandle(void)
{
    return ambulance_work_queue_handle;
}

