/**
 ******************************************************************************
 * @file           : police_tasks.c
 * @brief          : Template department task and 3-task worker pool for Police.
 ******************************************************************************
 */

/* Includes ------------------------------------------------------------------*/
#include "police_tasks.h"
#include "police_def.h"
#include "police_semaphores.h"
#include "police_queues.h"

/* Private defines -----------------------------------------------------------*/

/* Private macros ------------------------------------------------------------*/

/* Private typedef -----------------------------------------------------------*/

/* Private constants ---------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

/* Private function prototypes -----------------------------------------------*/

/* Private functions ---------------------------------------------------------*/

/* Exported functions --------------------------------------------------------*/

bool Police_Tasks_Init(void)
{
    /* TODO: Create 1 Police_DepartmentTask and 3 Police_OfficerTask tasks
     *       named "PoliceOfficer 1", "PoliceOfficer 2", "PoliceOfficer 3". */
    return false;
}

void Police_DepartmentTask(void *argument)
{
    /* TODO: Take Police_Semaphore_GetHandle(), pop Critical -> Warning -> Notice
     *       in strict order, and enqueue to Police_WorkQueue_GetHandle(). */
    (void)argument;
    for (;;)
    {
    }
}

void Police_OfficerTask(void *argument)
{
    /* TODO: Block on Police_WorkQueue_GetHandle(), print event via RTG_PRINTF,
     *       and perform POLICE_WORK_BUSY_WAIT_MS (300 ms) busy wait. */
    (void)argument;
    for (;;)
    {
    }
}

