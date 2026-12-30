/**
 ******************************************************************************
 * @file           : dispatcher_tasks.c
 * @brief          : Template Dispatcher routing task.
 ******************************************************************************
 */

/* Includes ------------------------------------------------------------------*/
#include "dispatcher_tasks.h"
#include "dispatcher_def.h"
#include "dispatcher_queues.h"

/* Private defines -----------------------------------------------------------*/

/* Private macros ------------------------------------------------------------*/

/* Private typedef -----------------------------------------------------------*/

/* Private constants ---------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

/* Private function prototypes -----------------------------------------------*/

/* Private functions ---------------------------------------------------------*/

/* Exported functions --------------------------------------------------------*/

bool Dispatcher_Task_Init(void)
{
    /* TODO: Call xTaskCreate(Dispatcher_Task, ...). */
    return false;
}

void Dispatcher_Task(void *argument)
{
    /* TODO: Block on Dispatcher_Queue_GetHandle(), then route by evt.department
     *       to Police_SendEvent / Fire_SendEvent / Ambulance_SendEvent /
     *       Maintenance_SendEvent (each routes by evt.severity internally). */
    (void)argument;
    for (;;)
    {
    }
}

