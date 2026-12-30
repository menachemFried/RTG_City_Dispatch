/**
 ******************************************************************************
 * @file           : heartbeat_tasks.c
 * @brief          : Template FreeRTOS task toggling the onboard heartbeat LED.
 ******************************************************************************
 */

/* Includes ------------------------------------------------------------------*/
#include "heartbeat_tasks.h"
#include "heartbeat_def.h"

/* Private defines -----------------------------------------------------------*/

/* Private macros ------------------------------------------------------------*/

/* Private typedef -----------------------------------------------------------*/

/* Private constants ---------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

/* Private function prototypes -----------------------------------------------*/

/* Private functions ---------------------------------------------------------*/

/* Exported functions --------------------------------------------------------*/

bool Heartbeat_Task_Init(void)
{
    /* TODO: Call xTaskCreate(Heartbeat_Task, ...). */
    return false;
}

void Heartbeat_Task(void *argument)
{
    /* TODO: Toggle onboard LED and call vTaskDelay(pdMS_TO_TICKS(HEARTBEAT_PERIOD_MS)). */
    (void)argument;
    for (;;)
    {
    }
}

