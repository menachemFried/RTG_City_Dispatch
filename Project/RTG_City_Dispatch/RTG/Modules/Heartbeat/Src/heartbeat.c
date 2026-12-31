/**
 ******************************************************************************
 * @file           : heartbeat.c
 * @brief          : Template entry point for the Heartbeat LED indicator module.
 ******************************************************************************
 */

/* Includes ------------------------------------------------------------------*/
#include "heartbeat.h"
#include "heartbeat_task.h"

/* Private defines -----------------------------------------------------------*/

/* Private macros ------------------------------------------------------------*/

/* Private typedef -----------------------------------------------------------*/

/* Private constants ---------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

/* Private function prototypes -----------------------------------------------*/

/* Private functions ---------------------------------------------------------*/

/* Exported functions --------------------------------------------------------*/
/**
 * @brief  Initializes the Heartbeat module by creating Heartbeat_Task.
 * @retval true if task creation succeeded, false on error or re-init.
 */
bool Heartbeat_Init(void)
{
    static bool initialized = false;

    if (initialized != false)
    {
        return false;
    }

    if (Heartbeat_Task_Init() == false)
    {
        return false;
    }

    initialized = true;
    return initialized;
}
