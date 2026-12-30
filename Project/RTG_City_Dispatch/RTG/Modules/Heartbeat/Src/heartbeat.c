/**
 ******************************************************************************
 * @file           : heartbeat.c
 * @brief          : Template entry point for the Heartbeat LED indicator module.
 ******************************************************************************
 */

/* Includes ------------------------------------------------------------------*/
#include "heartbeat.h"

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
    /* TODO: Guard double init and call Heartbeat_Task_Init(). */
    return false;
}
