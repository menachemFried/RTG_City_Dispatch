/**
 ******************************************************************************
 * @file           : maintenance.c
 * @brief          : Template public API and init orchestration for the Maintenance department module.
 ******************************************************************************
 */

/* Includes ------------------------------------------------------------------*/
#include "maintenance.h"
#include "maintenance_in_semaphores.h"
#include "maintenance_in_queues.h"
#include "maintenance_out_queue.h"
#include "maintenance_dep_task.h"
#include "maintenance_workers_tasks.h"

/* Private defines -----------------------------------------------------------*/

/* Private macros ------------------------------------------------------------*/

/* Private typedef -----------------------------------------------------------*/

/* Private constants ---------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

/* Private function prototypes -----------------------------------------------*/

/* Private functions ---------------------------------------------------------*/

/* Exported functions --------------------------------------------------------*/
/**
 * @brief  Initializes all Maintenance module resources in strict dependency order:
 *         1. Maintenance_InSemaphores_Init()
 *         2. Maintenance_InQueues_Init()
 *         3. Maintenance_OutQueue_Init()
 *         4. Maintenance_DepTask_Init()
 *         5. Maintenance_WorkersTasks_Init()
 * @retval true if every step succeeded, false on error or repeated call.
 */
bool Maintenance_Init(void)
{
    static bool initialized = false;

    if (initialized != false)
    {
        return false;
    }

    if (Maintenance_InSemaphores_Init() == false)
    {
        return false;
    }

    if (Maintenance_InQueues_Init() == false)
    {
        return false;
    }

    if (Maintenance_OutQueue_Init() == false)
    {
        return false;
    }

    if (Maintenance_DepTask_Init() == false)
    {
        return false;
    }

    if (Maintenance_WorkersTasks_Init() == false)
    {
        return false;
    }

    initialized = true;
    return initialized;
}

/**
 * @brief  Routes an incoming event from Dispatcher into the Maintenance severity
 *         queue matching evt->severity (Critical, Warning, or Notice), and
 *         gives the Maintenance In events counting semaphore so Maintenance_DepartmentTask wakes up.
 * @param  evt: Pointer to the event packet to enqueue (must not be NULL).
 * @retval true if enqueued successfully, false if invalid or target queue is full.
 */
bool Maintenance_SendEvent(const CityEvent_Packet_t *evt)
{
    /* TODO:
     * 1. Validate evt != NULL, fetch severity queue and In events semaphore handles.
     * 2. Call xQueueSend(sev_queue_handle, evt, wait_ticks).
     * 3. Call xSemaphoreGive(in_events_sem_handle) ONLY if xQueueSend returned pdPASS.
     */
    (void)evt;
    return false;
}
