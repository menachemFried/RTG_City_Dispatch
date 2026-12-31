/**
 ******************************************************************************
 * @file           : police_in_semaphores.c
 * @brief          : Template counting semaphores waking Police_DepartmentTask on incoming events and free workers.
 ******************************************************************************
 */

/* Includes ------------------------------------------------------------------*/
#include "police_in_semaphores.h"
#include <stddef.h>
#include "police_def.h"

/* Private defines -----------------------------------------------------------*/

/* Private macros ------------------------------------------------------------*/

/* Private typedef -----------------------------------------------------------*/

/* Private constants ---------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

/* Private function prototypes -----------------------------------------------*/

/* Private functions ---------------------------------------------------------*/

/* Exported functions --------------------------------------------------------*/
/**
 * @brief  Creates the two counting semaphores for the Police In layer:
 *         - Events semaphore: counts pending events across the 3 severity queues
 *           (initial 0U, max POLICE_EVENTS_SEM_MAX_COUNT). Updated by Dispatcher.
 *         - Workers semaphore: counts available/idle Police worker tasks
 *           (initial POLICE_WORKER_COUNT, max POLICE_WORKERS_SEM_MAX_COUNT). Updated by workers.
 * @retval true if both semaphores were created successfully, false on allocation failure or re-init.
 */
bool Police_InSemaphores_Init(void)
{
    /* TODO: Guard double init:
     * 1. Create events sem: xSemaphoreCreateCounting(POLICE_EVENTS_SEM_MAX_COUNT, 0U) + configASSERT.
     * 2. Create workers sem: xSemaphoreCreateCounting(POLICE_WORKERS_SEM_MAX_COUNT, POLICE_WORKER_COUNT) + configASSERT.
     * 3. Mark initialized = true only if both allocations succeeded, and return true.
     */
    return false;
}

/**
 * @brief  Returns the Police pending-events counting semaphore handle.
 * @retval SemaphoreHandle_t instance, or NULL if not initialized.
 */
SemaphoreHandle_t Police_InSemaphore_GetEventsHandle(void)
{
    /* TODO: Return static police_in_events_sem_handle. */
    return NULL;
}

/**
 * @brief  Returns the Police free-workers counting semaphore handle.
 * @retval SemaphoreHandle_t instance, or NULL if not initialized.
 */
SemaphoreHandle_t Police_InSemaphore_GetWorkersHandle(void)
{
    /* TODO: Return static police_in_workers_sem_handle. */
    return NULL;
}
