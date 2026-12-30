/**
 ******************************************************************************
 * @file           : heartbeat_tasks.c
 * @brief          : Template FreeRTOS task toggling an onboard LED as a liveness heartbeat.
 ******************************************************************************
 */

/* Includes ------------------------------------------------------------------*/
#include "heartbeat_tasks.h"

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
    /* TODO: Guard double init and call xTaskCreate(Heartbeat_Task, ...). */
    return false;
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
    for (;;)
    {
    }
}
