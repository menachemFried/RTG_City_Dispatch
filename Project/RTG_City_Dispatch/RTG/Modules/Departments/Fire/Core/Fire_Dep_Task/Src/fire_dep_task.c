/**
 ******************************************************************************
 * @file           : fire_dep_task.c
 * @brief          : Template Core department task draining In severity queues into Out work queue.
 ******************************************************************************
 */

/* Includes ------------------------------------------------------------------*/
#include "fire_dep_task.h"

/* Private defines -----------------------------------------------------------*/

/* Private macros ------------------------------------------------------------*/

/* Private typedef -----------------------------------------------------------*/

/* Private constants ---------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

/* Private function prototypes -----------------------------------------------*/

/* Private functions ---------------------------------------------------------*/

/* Exported functions --------------------------------------------------------*/
/**
 * @brief  Creates the FreeRTOS Fire_DepartmentTask instance.
 * @retval true if task creation succeeded, false on error or re-init.
 */
bool Fire_DepTask_Init(void)
{
    /* TODO: Guard double init and call xTaskCreate(Fire_DepartmentTask, ...). */
    return false;
}

/**
 * @brief  Blocks with 0% CPU on the Fire In counting semaphore. On each wakeup,
 *         checks Critical -> Warning -> Notice queues in strict priority order
 *         (timeout 0) and forwards the popped event into Fire_OutQueue_GetHandle().
 * @param  argument: Optional FreeRTOS task parameter (unused).
 */
void Fire_DepartmentTask(void *argument)
{
    /* TODO:
     * 1. Validate handles: in_sem_handle, crit/warn/notice_queue_handles, out_queue_handle.
     * 2. In while(1): take semaphore, pop Critical -> Warning -> Notice (timeout 0),
     *    and enqueue into out_queue_handle.
     */
    (void)argument;
    for (;;)
    {
    }
}
