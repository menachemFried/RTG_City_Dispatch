/**
 ******************************************************************************
 * @file           : fire_in_semaphores.c
 * @brief          : Template counting semaphores waking Fire_DepartmentTask on incoming events and free workers.
 ******************************************************************************
 */

/* Includes ------------------------------------------------------------------*/
#include "fire_in_semaphores.h"
#include <stddef.h>
#include "fire_def.h"

/* Private defines -----------------------------------------------------------*/

/* Private macros ------------------------------------------------------------*/

/* Private typedef -----------------------------------------------------------*/

/* Private constants ---------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/
static SemaphoreHandle_t fire_in_events_sem_handle  = NULL;
static SemaphoreHandle_t fire_in_workers_sem_handle = NULL;

/* Private function prototypes -----------------------------------------------*/

/* Private functions ---------------------------------------------------------*/

/* Exported functions --------------------------------------------------------*/
/**
 * @brief  Creates the two counting semaphores for the Fire In layer:
 *         - Events semaphore: counts pending events across the 3 severity queues
 *           (initial 0U, max FIRE_EVENTS_SEM_MAX_COUNT). Updated by Dispatcher.
 *         - Workers semaphore: counts available/idle Fire worker tasks
 *           (initial FIRE_WORKER_COUNT, max FIRE_WORKERS_SEM_MAX_COUNT). Updated by workers.
 * @retval true if both semaphores were created successfully, false on allocation failure or re-init.
 */
bool Fire_InSemaphores_Init(void)
{
    static bool initialized = false;

    if (initialized != false)
    {
        return false;
    }

    fire_in_events_sem_handle = xSemaphoreCreateCounting(FIRE_EVENTS_SEM_MAX_COUNT, 0U);
    configASSERT(fire_in_events_sem_handle != NULL);

    if (fire_in_events_sem_handle == NULL)
    {
        return false;
    }

    fire_in_workers_sem_handle = xSemaphoreCreateCounting(FIRE_WORKERS_SEM_MAX_COUNT, FIRE_WORKER_COUNT);
    configASSERT(fire_in_workers_sem_handle != NULL);

    if (fire_in_workers_sem_handle == NULL)
    {
        return false;
    }

    initialized = true;
    return initialized;
}

/**
 * @brief  Returns the Fire pending-events counting semaphore handle.
 * @retval SemaphoreHandle_t instance, or NULL if not initialized.
 */
SemaphoreHandle_t Fire_InSemaphore_GetEventsHandle(void)
{
    return fire_in_events_sem_handle;
}

/**
 * @brief  Returns the Fire free-workers counting semaphore handle.
 * @retval SemaphoreHandle_t instance, or NULL if not initialized.
 */
SemaphoreHandle_t Fire_InSemaphore_GetWorkersHandle(void)
{
    return fire_in_workers_sem_handle;
}
