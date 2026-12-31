/**
 ******************************************************************************
 * @file           : ambulance.c
 * @brief          : Template public API and init orchestration for the Ambulance department module.
 ******************************************************************************
 */

/* Includes ------------------------------------------------------------------*/
#include "ambulance.h"
#include "ambulance_in_semaphores.h"
#include "ambulance_in_queues.h"
#include "ambulance_out_queue.h"
#include "ambulance_dep_task.h"
#include "ambulance_workers_tasks.h"

/* Private defines -----------------------------------------------------------*/

/* Private macros ------------------------------------------------------------*/

/* Private typedef -----------------------------------------------------------*/

/* Private constants ---------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

/* Private function prototypes -----------------------------------------------*/

/* Private functions ---------------------------------------------------------*/

/* Exported functions --------------------------------------------------------*/
/**
 * @brief  Initializes all Ambulance module resources in strict dependency order:
 *         1. Ambulance_InSemaphores_Init()
 *         2. Ambulance_InQueues_Init()
 *         3. Ambulance_OutQueue_Init()
 *         4. Ambulance_DepTask_Init()
 *         5. Ambulance_WorkersTasks_Init()
 * @retval true if every step succeeded, false on error or repeated call.
 */
bool Ambulance_Init(void)
{
    static bool initialized = false;

    if (initialized != false)
    {
        return false;
    }

    if (Ambulance_InSemaphores_Init() == false)
    {
        return false;
    }

    if (Ambulance_InQueues_Init() == false)
    {
        return false;
    }

    if (Ambulance_OutQueue_Init() == false)
    {
        return false;
    }

    if (Ambulance_DepTask_Init() == false)
    {
        return false;
    }

    if (Ambulance_WorkersTasks_Init() == false)
    {
        return false;
    }

    initialized = true;
    return initialized;
}

/**
 * @brief  Routes an incoming event from Dispatcher into the Ambulance severity
 *         queue matching evt->severity (Critical, Warning, or Notice), and
 *         gives the Ambulance In events counting semaphore so Ambulance_DepartmentTask wakes up.
 * @param  evt: Pointer to the event packet to enqueue (must not be NULL).
 * @retval true if enqueued successfully, false if invalid or target queue is full.
 */
bool Ambulance_SendEvent(const CityEvent_Packet_t *evt)
{
    /* TODO:
     * 1. Validate evt != NULL, fetch severity queue and In events semaphore handles.
     * 2. Call xQueueSend(sev_queue_handle, evt, wait_ticks).
     * 3. Call xSemaphoreGive(in_events_sem_handle) ONLY if xQueueSend returned pdPASS.
     */
    (void)evt;
    return false;
}
