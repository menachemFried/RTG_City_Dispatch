/**
 ******************************************************************************
 * @file           : maintenance.c
 * @brief          : Template public API for the Maintenance department module.
 ******************************************************************************
 */

/* Includes ------------------------------------------------------------------*/
#include "maintenance.h"
#include "maintenance_semaphores.h"
#include "maintenance_queues.h"
#include "maintenance_tasks.h"

/* Private defines -----------------------------------------------------------*/

/* Private macros ------------------------------------------------------------*/

/* Private typedef -----------------------------------------------------------*/

/* Private constants ---------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

/* Private function prototypes -----------------------------------------------*/

/* Private functions ---------------------------------------------------------*/

/* Exported functions --------------------------------------------------------*/

bool Maintenance_Init(void)
{
    /* TODO: Init order: Semaphore -> Queues -> Tasks. */
    return false;
}

bool Maintenance_SendEvent(const CityEvent_Packet_t *evt)
{
    /* TODO: Select queue via Maintenance_SevQueue_GetHandle(evt->severity),
     *       enqueue non-blocking, then xSemaphoreGive(maintenance_sem_handle). */
    (void)evt;
    return false;
}

