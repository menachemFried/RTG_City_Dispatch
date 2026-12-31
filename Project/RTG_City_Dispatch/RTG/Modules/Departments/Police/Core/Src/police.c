/**
 ******************************************************************************
 * @file           : police.c
 * @brief          : Template public API and init orchestration for the Police department module.
 ******************************************************************************
 */

/* Includes ------------------------------------------------------------------*/
#include "police.h"
#include "police_in_semaphores.h"
#include "police_in_queues.h"
#include "police_out_queue.h"
#include "police_dep_task.h"
#include "police_workers_tasks.h"

/* Private defines -----------------------------------------------------------*/

/* Private macros ------------------------------------------------------------*/

/* Private typedef -----------------------------------------------------------*/

/* Private constants ---------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

/* Private function prototypes -----------------------------------------------*/

/* Private functions ---------------------------------------------------------*/

/* Exported functions --------------------------------------------------------*/
/**
 * @brief  Initializes all Police module resources in strict dependency order:
 *         1. Police_InSemaphores_Init()
 *         2. Police_InQueues_Init()
 *         3. Police_OutQueue_Init()
 *         4. Police_DepTask_Init()
 *         5. Police_WorkersTasks_Init()
 * @retval true if every step succeeded, false on error or repeated call.
 */
bool Police_Init(void)
{
    static bool initialized = false;

    if (initialized != false)
    {
        return false;
    }

    if (Police_InSemaphores_Init() == false)
    {
        return false;
    }

    if (Police_InQueues_Init() == false)
    {
        return false;
    }

    if (Police_OutQueue_Init() == false)
    {
        return false;
    }

    if (Police_DepTask_Init() == false)
    {
        return false;
    }

    if (Police_WorkersTasks_Init() == false)
    {
        return false;
    }

    initialized = true;
    return initialized;
}

/**
 * @brief  Routes an incoming event from Dispatcher into the Police severity
 *         queue matching evt->severity (Critical, Warning, or Notice), and
 *         gives the Police In events counting semaphore so Police_DepartmentTask wakes up.
 * @param  evt: Pointer to the event packet to enqueue (must not be NULL).
 * @retval true if enqueued successfully, false if invalid or target queue is full.
 */
bool Police_SendEvent(const CityEvent_Packet_t *evt)
{
    /* TODO:
     * 1. Validate evt != NULL, fetch severity queue and In events semaphore handles.
     * 2. Call xQueueSend(sev_queue_handle, evt, wait_ticks).
     * 3. Call xSemaphoreGive(in_events_sem_handle) ONLY if xQueueSend returned pdPASS.
     */
    (void)evt;
    return false;
}
