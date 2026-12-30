/**
 ******************************************************************************
 * @file           : maintenance_tasks.c
 * @brief          : Template department task and 3-task worker pool for Maintenance.
 ******************************************************************************
 */

/* Includes ------------------------------------------------------------------*/
#include "maintenance_tasks.h"
#include "maintenance_def.h"
#include "maintenance_semaphores.h"
#include "maintenance_queues.h"

/* Private defines -----------------------------------------------------------*/

/* Private macros ------------------------------------------------------------*/

/* Private typedef -----------------------------------------------------------*/

/* Private constants ---------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

/* Private function prototypes -----------------------------------------------*/

/* Private functions ---------------------------------------------------------*/

/* Exported functions --------------------------------------------------------*/

bool Maintenance_Tasks_Init(void)
{
    /* TODO: Create 1 Maintenance_DepartmentTask and 3 Maintenance_TechnicianTask tasks
     *       named "Technician 1", "Technician 2", "Technician 3". */
    return false;
}

void Maintenance_DepartmentTask(void *argument)
{
    /* TODO: Take Maintenance_Semaphore_GetHandle(), pop Critical -> Warning -> Notice
     *       in strict order, and enqueue to Maintenance_WorkQueue_GetHandle(). */
    (void)argument;
    for (;;)
    {
    }
}

void Maintenance_TechnicianTask(void *argument)
{
    /* TODO: Block on Maintenance_WorkQueue_GetHandle(), print event via RTG_PRINTF,
     *       and perform MAINTENANCE_WORK_BUSY_WAIT_MS (300 ms) busy wait. */
    (void)argument;
    for (;;)
    {
    }
}

