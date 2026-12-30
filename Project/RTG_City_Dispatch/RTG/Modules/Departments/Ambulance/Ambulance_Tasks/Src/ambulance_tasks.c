/**
 ******************************************************************************
 * @file           : ambulance_tasks.c
 * @brief          : Template department task and 3-task worker pool for Ambulance.
 ******************************************************************************
 */

/* Includes ------------------------------------------------------------------*/
#include "ambulance_tasks.h"
#include "ambulance_def.h"
#include "ambulance_semaphores.h"
#include "ambulance_queues.h"

/* Private defines -----------------------------------------------------------*/

/* Private macros ------------------------------------------------------------*/

/* Private typedef -----------------------------------------------------------*/

/* Private constants ---------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

/* Private function prototypes -----------------------------------------------*/

/* Private functions ---------------------------------------------------------*/

/* Exported functions --------------------------------------------------------*/

bool Ambulance_Tasks_Init(void)
{
    /* TODO: Create 1 Ambulance_DepartmentTask and 3 Ambulance_UnitTask tasks
     *       named "Ambulance 1", "Ambulance 2", "Ambulance 3". */
    return false;
}

void Ambulance_DepartmentTask(void *argument)
{
    /* TODO: Take Ambulance_Semaphore_GetHandle(), pop Critical -> Warning -> Notice
     *       in strict order, and enqueue to Ambulance_WorkQueue_GetHandle(). */
    (void)argument;
    for (;;)
    {
    }
}

void Ambulance_UnitTask(void *argument)
{
    /* TODO: Block on Ambulance_WorkQueue_GetHandle(), print event via RTG_PRINTF,
     *       and perform AMBULANCE_WORK_BUSY_WAIT_MS (300 ms) busy wait. */
    (void)argument;
    for (;;)
    {
    }
}

