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
    /* TODO: Guard double init:
     * 1. Create events sem: xSemaphoreCreateCounting(MAINTENANCE_EVENTS_SEM_MAX_COUNT, 0U) + configASSERT.
     * 2. Create workers sem: xSemaphoreCreateCounting(MAINTENANCE_WORKERS_SEM_MAX_COUNT, MAINTENANCE_WORKER_COUNT) + configASSERT.
     * 3. Mark initialized = true only if both allocations succeeded, and return true.
     */
    return false;
}

/**
 * @brief  Returns the Maintenance pending-events counting semaphore handle.
 * @retval SemaphoreHandle_t instance, or NULL if not initialized.
 */
SemaphoreHandle_t Maintenance_InSemaphore_GetEventsHandle(void)
{
    /* TODO: Return static maintenance_in_events_sem_handle. */
    return NULL;
}

/**
 * @brief  Returns the Maintenance free-workers counting semaphore handle.
 * @retval SemaphoreHandle_t instance, or NULL if not initialized.
 */
SemaphoreHandle_t Maintenance_InSemaphore_GetWorkersHandle(void)
{
    /* TODO: Return static maintenance_in_workers_sem_handle. */
    return NULL;
}
