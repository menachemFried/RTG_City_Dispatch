/**
 ******************************************************************************
 * @file           : fire.c
 * @brief          : Template public API and init orchestration for the Fire department module.
 ******************************************************************************
 */

/* Includes ------------------------------------------------------------------*/
#include "fire.h"
#include "fire_in_semaphores.h"
#include "fire_in_queues.h"
#include "fire_out_queue.h"
#include "fire_dep_task.h"
#include "fire_workers_tasks.h"

/* Private defines -----------------------------------------------------------*/

/* Private macros ------------------------------------------------------------*/

/* Private typedef -----------------------------------------------------------*/

/* Private constants ---------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

/* Private function prototypes -----------------------------------------------*/

/* Private functions ---------------------------------------------------------*/

/* Exported functions --------------------------------------------------------*/
/**
 * @brief  Initializes all Fire module resources in strict dependency order:
 *         1. Fire_InSemaphores_Init()
 *         2. Fire_InQueues_Init()
 *         3. Fire_OutQueue_Init()
 *         4. Fire_DepTask_Init()
 *         5. Fire_WorkersTasks_Init()
 * @retval true if every step succeeded, false on error or repeated call.
 */
bool Fire_Init(void)
{
    static bool initialized = false;

    if (initialized != false)
    {
        return false;
    }

    if (Fire_InSemaphores_Init() == false)
    {
        return false;
    }

    if (Fire_InQueues_Init() == false)
    {
        return false;
    }

    if (Fire_OutQueue_Init() == false)
    {
        return false;
    }

    if (Fire_DepTask_Init() == false)
    {
        return false;
    }

    if (Fire_WorkersTasks_Init() == false)
    {
        return false;
    }

    initialized = true;
    return initialized;
}

/**
 * @brief  Routes an incoming event from Dispatcher into the Fire severity
 *         queue matching evt->severity (Critical, Warning, or Notice), and
 *         gives the Fire In events counting semaphore so Fire_DepartmentTask wakes up.
 * @param  evt: Pointer to the event packet to enqueue (must not be NULL).
 * @retval true if enqueued successfully, false if invalid or target queue is full.
 */
bool Fire_SendEvent(const CityEvent_Packet_t *evt)
{
    /* TODO:
     * 1. Validate evt != NULL, fetch severity queue and In events semaphore handles.
     * 2. Call xQueueSend(sev_queue_handle, evt, wait_ticks).
     * 3. Call xSemaphoreGive(in_events_sem_handle) ONLY if xQueueSend returned pdPASS.
     */
    (void)evt;
    return false;
}
