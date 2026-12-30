/**
 ******************************************************************************
 * @file           : dispatcher_task.c
 * @brief          : Template Core Dispatcher task routing incoming events to departments.
 ******************************************************************************
 */

/* Includes ------------------------------------------------------------------*/
#include "dispatcher_task.h"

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
    /* TODO: Guard double init and call xTaskCreate(Dispatcher_Task, ...). */
    return false;
}

/**
 * @brief  Blocks on Dispatcher_Queue_GetHandle(). For each received event,
 *         calls the matching department API (Police_SendEvent / Fire_SendEvent /
 *         Ambulance_SendEvent / Maintenance_SendEvent) and updates City Log counters.
 * @param  argument: Optional FreeRTOS task parameter (unused).
 */
void Dispatcher_Task(void *argument)
{
    /* TODO:
     * 1. Validate rx_queue_handle = Dispatcher_Queue_GetHandle().
     * 2. In while(1): block on xQueueReceive, switch on evt.department,
     *    call <Dept>_SendEvent(&evt), and update dispatched/dropped counters.
     */
    (void)argument;
    for (;;)
    {
    }
}
