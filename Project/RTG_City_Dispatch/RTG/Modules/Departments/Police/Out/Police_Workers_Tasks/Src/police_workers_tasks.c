/**
 ******************************************************************************
 * @file           : police_workers_tasks.c
 * @brief          : Template 3-task worker thread pool executing events for the Police department.
 ******************************************************************************
 */

/* Includes ------------------------------------------------------------------*/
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
 * @brief  Creates all POLICE_WORKER_COUNT (3) worker tasks with distinct debug names
 *         ("PoliceOfficer 1", "PoliceOfficer 2", "PoliceOfficer 3") and 1-based IDs.
 * @retval true if every worker task was created, false on error or re-init.
 */
bool Police_WorkersTasks_Init(void)
{
    /* TODO: Guard double init and create 3 Police_OfficerTask tasks passing (i + 1U) as ID. */
    return false;
}

/**
 * @brief  Worker loop shared by the 3 Police worker instances.
 *         Blocks on Police_OutQueue_GetHandle() when idle (requirement 9d);
 *         on event, prints department/worker/severity/address via RTG_PRINTF,
 *         simulates processing with a POLICE_WORK_BUSY_WAIT_MS (300 ms) busy wait (9c),
 *         and releases one token to Police_InSemaphore_GetWorkersHandle().
 * @param  argument: 1-based worker ID cast from uintptr_t.
 */
void Police_OfficerTask(void *argument)
{
    /* TODO:
     * 1. Extract worker_id = (uint32_t)(uintptr_t)argument.
     * 2. Validate out_queue_handle = Police_OutQueue_GetHandle()
     *    and in_workers_sem_handle = Police_InSemaphore_GetWorkersHandle().
     * 3. In while(1): block on xQueueReceive(..., portMAX_DELAY), log via RTG_PRINTF(),
     *    busy-wait POLICE_WORK_BUSY_WAIT_MS (300 ms), and call xSemaphoreGive(in_workers_sem_handle).
     */
    (void)argument;
    for (;;)
    {
    }
}
