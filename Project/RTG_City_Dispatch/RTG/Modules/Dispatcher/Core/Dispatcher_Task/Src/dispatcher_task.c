/**
 ******************************************************************************
 * @file           : dispatcher_task.c
 * @brief          : Template Core Dispatcher task routing incoming events to departments.
 ******************************************************************************
 */

/* Includes ------------------------------------------------------------------*/
#include "dispatcher_task.h"
#include "FreeRTOS.h"
#include "task.h"
#include "dispatcher_def.h"

/* Private defines -----------------------------------------------------------*/

/* Private macros ------------------------------------------------------------*/

/* Private typedef -----------------------------------------------------------*/

/* Private constants ---------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

/* Private function prototypes -----------------------------------------------*/

/* Private functions ---------------------------------------------------------*/

/* Exported functions --------------------------------------------------------*/
/**
 * @brief  Creates the FreeRTOS Dispatcher_Task instance.
 * @retval true if task creation succeeded, false on error or re-init.
 */
bool Dispatcher_Task_Init(void)
{
    static bool initialized = false;

    if (initialized != false)
    {
        return false;
    }

    BaseType_t task_created = xTaskCreate(
        Dispatcher_Task,
        DISPATCHER_TASK_NAME,
        DISPATCHER_TASK_STACK_WORDS,
        NULL,
        DISPATCHER_TASK_PRIORITY,
        NULL);

    configASSERT(task_created == pdPASS);

    if (task_created != pdPASS)
    {
        return false;
    }

    initialized = true;
    return initialized;
}

/**
 * @brief  Blocks on Dispatcher_InQueue_GetHandle(). For each received event,
 *         calls the matching department API (Police_SendEvent / Fire_SendEvent /
 *         Ambulance_SendEvent / Maintenance_SendEvent) and updates City Log counters.
 * @param  argument: Optional FreeRTOS task parameter (unused).
 */
void Dispatcher_Task(void *argument)
{
    /* TODO:
     * 1. Validate rx_queue_handle = Dispatcher_InQueue_GetHandle().
     * 2. In while(1): block on xQueueReceive, switch on evt.department,
     *    call <Dept>_SendEvent(&evt), and update dispatched/dropped counters.
     */
    (void)argument;
    while (1)
    {
        vTaskDelay(pdMS_TO_TICKS(10U));
    }
}
