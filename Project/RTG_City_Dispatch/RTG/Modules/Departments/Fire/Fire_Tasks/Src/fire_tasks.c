/**
 ******************************************************************************
 * @file           : fire_tasks.c
 * @brief          : Template department task and 3-task worker pool for Fire.
 ******************************************************************************
 */

/* Includes ------------------------------------------------------------------*/
#include "fire_tasks.h"
#include "fire_def.h"
#include "fire_semaphores.h"
#include "fire_queues.h"

/* Private defines -----------------------------------------------------------*/

/* Private macros ------------------------------------------------------------*/

/* Private typedef -----------------------------------------------------------*/

/* Private constants ---------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

/* Private function prototypes -----------------------------------------------*/

/* Private functions ---------------------------------------------------------*/

/* Exported functions --------------------------------------------------------*/

bool Fire_Tasks_Init(void)
{
    /* TODO: Create 1 Fire_DepartmentTask and 3 Fire_FirefighterTask tasks
     *       named "Firefighter 1", "Firefighter 2", "Firefighter 3". */
    return false;
}

void Fire_DepartmentTask(void *argument)
{
    /* TODO: Take Fire_Semaphore_GetHandle(), pop Critical -> Warning -> Notice
     *       in strict order, and enqueue to Fire_WorkQueue_GetHandle(). */
    (void)argument;
    for (;;)
    {
    }
}

void Fire_FirefighterTask(void *argument)
{
    /* TODO: Block on Fire_WorkQueue_GetHandle(), print event via RTG_PRINTF,
     *       and perform FIRE_WORK_BUSY_WAIT_MS (300 ms) busy wait. */
    (void)argument;
    for (;;)
    {
    }
}

