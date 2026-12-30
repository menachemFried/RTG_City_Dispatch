/**
 ******************************************************************************
 * @file           : maintenance_in_semaphore.c
 * @brief          : Template counting semaphore waking Maintenance_DepartmentTask on incoming events.
 ******************************************************************************
 */

/* Includes ------------------------------------------------------------------*/
#include "maintenance_in_semaphore.h"
#include <stddef.h>

/* Private defines -----------------------------------------------------------*/

/* Private macros ------------------------------------------------------------*/

/* Private typedef -----------------------------------------------------------*/

/* Private constants ---------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

/* Private function prototypes -----------------------------------------------*/

/* Private functions ---------------------------------------------------------*/

/* Exported functions --------------------------------------------------------*/
/**
 * @brief  Creates the counting semaphore used to wake Maintenance_DepartmentTask
 *         with a 1:1 token count for every queued event across the 3 severity queues.
 * @retval true if created successfully, false on allocation failure or re-init.
 */
bool Maintenance_InSemaphore_Init(void)
{
    /* TODO: Guard double init, call xSemaphoreCreateCounting(MAINTENANCE_SEM_MAX_COUNT, 0U),
     *       configASSERT non-NULL, mark initialized = true, and return true. */
    return false;
}

/**
 * @brief  Returns the Maintenance In counting semaphore handle.
 * @retval SemaphoreHandle_t instance, or NULL if not initialized.
 */
SemaphoreHandle_t Maintenance_InSemaphore_GetHandle(void)
{
    /* TODO: Return static maintenance_in_sem_handle. */
    return NULL;
}
