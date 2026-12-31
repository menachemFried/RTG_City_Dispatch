/**
 ******************************************************************************
 * @file           : ambulance_in_semaphores.c
 * @brief          : Template counting semaphores waking Ambulance_DepartmentTask on incoming events and free workers.
 ******************************************************************************
 */

/* Includes ------------------------------------------------------------------*/
#include "ambulance_in_semaphores.h"
#include <stddef.h>
#include "ambulance_def.h"

/* Private defines -----------------------------------------------------------*/

/* Private macros ------------------------------------------------------------*/

/* Private typedef -----------------------------------------------------------*/

/* Private constants ---------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/
static SemaphoreHandle_t ambulance_in_events_sem_handle  = NULL;
static SemaphoreHandle_t ambulance_in_workers_sem_handle = NULL;

/* Private function prototypes -----------------------------------------------*/

/* Private functions ---------------------------------------------------------*/

/* Exported functions --------------------------------------------------------*/
/**
 * @brief  Creates the two counting semaphores for the Ambulance In layer:
 *         - Events semaphore: counts pending events across the 3 severity queues
 *           (initial 0U, max AMBULANCE_EVENTS_SEM_MAX_COUNT). Updated by Dispatcher.
 *         - Workers semaphore: counts available/idle Ambulance worker tasks
 *           (initial AMBULANCE_WORKER_COUNT, max AMBULANCE_WORKERS_SEM_MAX_COUNT). Updated by workers.
 * @retval true if both semaphores were created successfully, false on allocation failure or re-init.
 */
bool Ambulance_InSemaphores_Init(void)
{
    static bool initialized = false;

    if (initialized != false)
    {
        return false;
    }

    ambulance_in_events_sem_handle = xSemaphoreCreateCounting(AMBULANCE_EVENTS_SEM_MAX_COUNT, 0U);
    configASSERT(ambulance_in_events_sem_handle != NULL);

    if (ambulance_in_events_sem_handle == NULL)
    {
        return false;
    }

    ambulance_in_workers_sem_handle = xSemaphoreCreateCounting(AMBULANCE_WORKERS_SEM_MAX_COUNT, AMBULANCE_WORKER_COUNT);
    configASSERT(ambulance_in_workers_sem_handle != NULL);

    if (ambulance_in_workers_sem_handle == NULL)
    {
        return false;
    }

    initialized = true;
    return initialized;
}

/**
 * @brief  Returns the Ambulance pending-events counting semaphore handle.
 * @retval SemaphoreHandle_t instance, or NULL if not initialized.
 */
SemaphoreHandle_t Ambulance_InSemaphore_GetEventsHandle(void)
{
    return ambulance_in_events_sem_handle;
}

/**
 * @brief  Returns the Ambulance free-workers counting semaphore handle.
 * @retval SemaphoreHandle_t instance, or NULL if not initialized.
 */
SemaphoreHandle_t Ambulance_InSemaphore_GetWorkersHandle(void)
{
    return ambulance_in_workers_sem_handle;
}
