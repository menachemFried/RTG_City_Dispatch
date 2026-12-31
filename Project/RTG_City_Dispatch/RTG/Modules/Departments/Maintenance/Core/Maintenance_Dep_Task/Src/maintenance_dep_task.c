/**
 ******************************************************************************
 * @file           : maintenance_dep_task.c
 * @brief          : Template Core department task draining In severity queues into Out work queue.
 ******************************************************************************
 */

/* Includes ------------------------------------------------------------------*/
#include "maintenance_dep_task.h"

/* Private defines -----------------------------------------------------------*/

/* Private macros ------------------------------------------------------------*/

/* Private typedef -----------------------------------------------------------*/

/* Private constants ---------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

/* Private function prototypes -----------------------------------------------*/

/* Private functions ---------------------------------------------------------*/

/* Exported functions --------------------------------------------------------*/
/**
 * @brief  Creates the FreeRTOS Maintenance_DepartmentTask instance.
 * @retval true if task creation succeeded, false on error or re-init.
 */
bool Maintenance_DepTask_Init(void)
{
    /* TODO: Guard double init and call xTaskCreate(Maintenance_DepartmentTask, ...). */
    return false;
}

/**
 * @brief  Blocks with 0% CPU on the Maintenance In events semaphore and then on
 *         the free-workers semaphore so events stay prioritized inside the 3
 *         severity queues whenever all workers are busy. Once a worker is free,
 *         checks Critical -> Warning -> Notice queues in strict priority order
 *         (timeout 0) and forwards the popped event into Maintenance_OutQueue_GetHandle().
 * @param  argument: Optional FreeRTOS task parameter (unused).
 */
void Maintenance_DepartmentTask(void *argument)
{
    /* TODO:
     * 1. Validate handles: in_events_sem_handle, in_workers_sem_handle,
     *    crit/warn/notice_queue_handles, out_queue_handle.
     * 2. In while(1):
     *    a. xSemaphoreTake(in_events_sem_handle, portMAX_DELAY)
     *    b. xSemaphoreTake(in_workers_sem_handle, portMAX_DELAY)
     *    c. Pop Critical -> Warning -> Notice (timeout 0) and enqueue into out_queue_handle.
     */
    (void)argument;
    for (;;)
    {
    }
}
