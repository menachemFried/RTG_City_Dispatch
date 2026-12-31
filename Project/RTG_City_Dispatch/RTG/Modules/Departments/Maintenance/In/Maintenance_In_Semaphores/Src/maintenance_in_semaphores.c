/**
 ******************************************************************************
 * @file           : maintenance_in_semaphores.c
 * @brief          : Template counting semaphores waking Maintenance_DepartmentTask on incoming events and free workers.
 ******************************************************************************
 */

/* Includes ------------------------------------------------------------------*/
#include "maintenance_in_semaphores.h"
#include <stddef.h>
#include "maintenance_def.h"

/* Private defines -----------------------------------------------------------*/

/* Private macros ------------------------------------------------------------*/

/* Private typedef -----------------------------------------------------------*/

/* Private constants ---------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/
static SemaphoreHandle_t maintenance_in_events_sem_handle  = NULL;
static SemaphoreHandle_t maintenance_in_workers_sem_handle = NULL;

/* Private function prototypes -----------------------------------------------*/

/* Private functions ---------------------------------------------------------*/

/* Exported functions --------------------------------------------------------*/
/**
 * @brief  Creates the two counting semaphores for the Maintenance In layer:
 *         - Events semaphore: counts pending events across the 3 severity queues
 *           (initial 0U, max MAINTENANCE_EVENTS_SEM_MAX_COUNT). Updated by Dispatcher.
 *         - Workers semaphore: counts available/idle Maintenance worker tasks
 *           (initial MAINTENANCE_WORKER_COUNT, max MAINTENANCE_WORKERS_SEM_MAX_COUNT). Updated by workers.
 * @retval true if both semaphores were created successfully, false on allocation failure or re-init.
 */
bool Maintenance_InSemaphores_Init(void)
{
    static bool initialized = false;

    if (initialized != false)
    {
        return false;
    }

    maintenance_in_events_sem_handle = xSemaphoreCreateCounting(MAINTENANCE_EVENTS_SEM_MAX_COUNT, 0U);
    configASSERT(maintenance_in_events_sem_handle != NULL);

    if (maintenance_in_events_sem_handle == NULL)
    {
        return false;
    }

    maintenance_in_workers_sem_handle = xSemaphoreCreateCounting(MAINTENANCE_WORKERS_SEM_MAX_COUNT, MAINTENANCE_WORKER_COUNT);
    configASSERT(maintenance_in_workers_sem_handle != NULL);

    if (maintenance_in_workers_sem_handle == NULL)
    {
        return false;
    }

    initialized = true;
    return initialized;
}

/**
 * @brief  Returns the Maintenance pending-events counting semaphore handle.
 * @retval SemaphoreHandle_t instance, or NULL if not initialized.
 */
SemaphoreHandle_t Maintenance_InSemaphore_GetEventsHandle(void)
{
    return maintenance_in_events_sem_handle;
}

/**
 * @brief  Returns the Maintenance free-workers counting semaphore handle.
 * @retval SemaphoreHandle_t instance, or NULL if not initialized.
 */
SemaphoreHandle_t Maintenance_InSemaphore_GetWorkersHandle(void)
{
    return maintenance_in_workers_sem_handle;
}
