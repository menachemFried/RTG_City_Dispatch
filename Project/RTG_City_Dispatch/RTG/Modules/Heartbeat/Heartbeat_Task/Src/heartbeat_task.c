/**
 ******************************************************************************
 * @file           : heartbeat_task.c
 * @brief          : Template FreeRTOS task toggling an onboard LED as a liveness heartbeat.
 ******************************************************************************
 */

/* Includes ------------------------------------------------------------------*/
#include "heartbeat_task.h"
#include "FreeRTOS.h"
#include "task.h"
#include "heartbeat_def.h"

/* Private defines -----------------------------------------------------------*/

/* Private macros ------------------------------------------------------------*/

/* Private typedef -----------------------------------------------------------*/

/* Private constants ---------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

/* Private function prototypes -----------------------------------------------*/

/* Private functions ---------------------------------------------------------*/

/* Exported functions --------------------------------------------------------*/
/**
 * @brief  Creates the FreeRTOS Heartbeat_Task instance.
 * @retval true if xTaskCreate returned pdPASS, false on error or re-init.
 */
bool Heartbeat_Task_Init(void)
{
    static bool initialized = false;

    if (initialized != false)
    {
        return false;
    }

    BaseType_t task_created = xTaskCreate(
        Heartbeat_Task,
        HEARTBEAT_TASK_NAME,
        HEARTBEAT_TASK_STACK_WORDS,
        NULL,
        HEARTBEAT_TASK_PRIORITY,
        NULL);

    configASSERT(task_created == pdPASS);

    if (task_created != pdPASS)
    {
        return false;
    }

    initialized = true;
    return initialized;
}

/**
 * @brief  Periodically toggles the selected onboard Nucleo LED and sleeps in
 *         blocking mode for HEARTBEAT_PERIOD_MS so CPU time is yielded cleanly.
 * @param  argument: Optional FreeRTOS task parameter (unused).
 */
void Heartbeat_Task(void *argument)
{
    /* TODO: Choose onboard LED pin, toggle with HAL_GPIO_TogglePin(), and sleep
     *       via vTaskDelay(pdMS_TO_TICKS(HEARTBEAT_PERIOD_MS)). */
    (void)argument;
    while (1)
    {
        vTaskDelay(pdMS_TO_TICKS(10U));
    }
}
