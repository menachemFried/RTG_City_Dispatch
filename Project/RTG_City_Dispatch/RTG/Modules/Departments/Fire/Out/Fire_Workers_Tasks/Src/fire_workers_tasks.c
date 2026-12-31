/**
 ******************************************************************************
 * @file           : fire_workers_tasks.c
 * @brief          : Template 3-task worker thread pool executing events for the Fire department.
 ******************************************************************************
 */

/* Includes ------------------------------------------------------------------*/
#include "fire_workers_tasks.h"
#include <stdint.h>
#include <stdio.h>
#include "FreeRTOS.h"
#include "task.h"
#include "fire_def.h"

/* Private defines -----------------------------------------------------------*/

/* Private macros ------------------------------------------------------------*/

/* Private typedef -----------------------------------------------------------*/

/* Private constants ---------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

/* Private function prototypes -----------------------------------------------*/

/* Private functions ---------------------------------------------------------*/

/* Exported functions --------------------------------------------------------*/
/**
 * @brief  Creates all FIRE_WORKER_COUNT (3) worker tasks with distinct debug names
 *         ("Firefighter 1", "Firefighter 2", "Firefighter 3") and 1-based IDs.
 * @retval true if every worker task was created, false on error or re-init.
 */
bool Fire_WorkersTasks_Init(void)
{
    static bool initialized = false;

    if (initialized != false)
    {
        return false;
    }

    for (uint32_t i = 0U; i < FIRE_WORKER_COUNT; i++)
    {
        char task_name[configMAX_TASK_NAME_LEN];
        (void)snprintf(task_name, sizeof(task_name), "%s %u",
                       FIRE_WORKER_NAME_PREFIX, (unsigned int)(i + 1U));

        BaseType_t task_created = xTaskCreate(
            Fire_FirefighterTask,
            task_name,
            FIRE_WORKER_STACK_WORDS,
            (void *)(uintptr_t)(i + 1U),
            FIRE_WORKER_PRIORITY,
            NULL);

        configASSERT(task_created == pdPASS);

        if (task_created != pdPASS)
        {
            return false;
        }
    }

    initialized = true;
    return initialized;
}

/**
 * @brief  Worker loop shared by the 3 Fire worker instances.
 *         Blocks on Fire_OutQueue_GetHandle() when idle (requirement 9d);
 *         on event, prints department/worker/severity/address via RTG_PRINTF,
 *         simulates processing with a FIRE_WORK_BUSY_WAIT_MS (300 ms) busy wait (9c),
 *         and releases one token to Fire_InSemaphore_GetWorkersHandle().
 * @param  argument: 1-based worker ID cast from uintptr_t.
 */
void Fire_FirefighterTask(void *argument)
{
    /* TODO:
     * 1. Extract worker_id = (uint32_t)(uintptr_t)argument.
     * 2. Validate out_queue_handle = Fire_OutQueue_GetHandle()
     *    and in_workers_sem_handle = Fire_InSemaphore_GetWorkersHandle().
     * 3. In while(1): block on xQueueReceive(..., portMAX_DELAY), log via RTG_PRINTF(),
     *    busy-wait FIRE_WORK_BUSY_WAIT_MS (300 ms), and call xSemaphoreGive(in_workers_sem_handle).
     */
    (void)argument;
    while (1)
    {
        vTaskDelay(pdMS_TO_TICKS(10U));
    }
}
