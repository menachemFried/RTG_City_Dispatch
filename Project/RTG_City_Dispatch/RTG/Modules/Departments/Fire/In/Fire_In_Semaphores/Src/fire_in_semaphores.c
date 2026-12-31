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
    /* TODO: Guard double init:
     * 1. Create events sem: xSemaphoreCreateCounting(FIRE_EVENTS_SEM_MAX_COUNT, 0U) + configASSERT.
     * 2. Create workers sem: xSemaphoreCreateCounting(FIRE_WORKERS_SEM_MAX_COUNT, FIRE_WORKER_COUNT) + configASSERT.
     * 3. Mark initialized = true only if both allocations succeeded, and return true.
     */
    return false;
}

/**
 * @brief  Returns the Fire pending-events counting semaphore handle.
 * @retval SemaphoreHandle_t instance, or NULL if not initialized.
 */
SemaphoreHandle_t Fire_InSemaphore_GetEventsHandle(void)
{
    /* TODO: Return static fire_in_events_sem_handle. */
    return NULL;
}

/**
 * @brief  Returns the Fire free-workers counting semaphore handle.
 * @retval SemaphoreHandle_t instance, or NULL if not initialized.
 */
SemaphoreHandle_t Fire_InSemaphore_GetWorkersHandle(void)
{
    /* TODO: Return static fire_in_workers_sem_handle. */
    return NULL;
}
