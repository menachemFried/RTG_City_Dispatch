/**
 ******************************************************************************
 * @file           : fire_in_semaphore.c
 * @brief          : Template counting semaphore waking Fire_DepartmentTask on incoming events.
 ******************************************************************************
 */

/* Includes ------------------------------------------------------------------*/
#include "fire_in_semaphore.h"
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
 * @brief  Creates the counting semaphore used to wake Fire_DepartmentTask
 *         with a 1:1 token count for every queued event across the 3 severity queues.
 * @retval true if created successfully, false on allocation failure or re-init.
 */
bool Fire_InSemaphore_Init(void)
{
    /* TODO: Guard double init, call xSemaphoreCreateCounting(FIRE_SEM_MAX_COUNT, 0U),
     *       configASSERT non-NULL, mark initialized = true, and return true. */
    return false;
}

/**
 * @brief  Returns the Fire In counting semaphore handle.
 * @retval SemaphoreHandle_t instance, or NULL if not initialized.
 */
SemaphoreHandle_t Fire_InSemaphore_GetHandle(void)
{
    /* TODO: Return static fire_in_sem_handle. */
    return NULL;
}
