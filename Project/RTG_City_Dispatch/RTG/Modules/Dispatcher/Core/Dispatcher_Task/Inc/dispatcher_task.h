/**
 ******************************************************************************
 * @file           : dispatcher_task.h
 * @brief          : Core routing task header for the Dispatcher module.
 ******************************************************************************
 */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef DISPATCHER_TASK_H_
#define DISPATCHER_TASK_H_

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include <stdbool.h>

/* Exported defines ----------------------------------------------------------*/

/* Exported macros -----------------------------------------------------------*/

/* Exported types ------------------------------------------------------------*/

/* Exported constants --------------------------------------------------------*/

/* Exported variables --------------------------------------------------------*/

/* Exported functions prototypes ---------------------------------------------*/
/**
 * @brief  Spawns the FreeRTOS Dispatcher routing task.
 * @retval true if xTaskCreate returned pdPASS, false on error or re-init.
 */
bool Dispatcher_Task_Init(void);

/**
 * @brief  Receives validated events from Dispatcher In queue and routes each
 *         event to Police, Fire, Ambulance, or Maintenance by evt.department.
 * @param  argument: Optional FreeRTOS task parameter (unused).
 */
void Dispatcher_Task(void *argument);

#ifdef __cplusplus
}
#endif

#endif /* DISPATCHER_TASK_H_ */
