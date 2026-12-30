/**
 ******************************************************************************
 * @file           : udp_server_tasks.h
 * @brief          : Header for udp_server_tasks.c file.
 ******************************************************************************
 */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef UDP_SERVER_TASKS_H_
#define UDP_SERVER_TASKS_H_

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
 * @brief  Spawns the FreeRTOS UDP Server task.
 * @retval true if task creation succeeded, false otherwise.
 */
bool UdpServer_Task_Init(void);

/**
 * @brief  Entry point of the UDP Server task (LwIP Netconn on port 7).
 * @param  argument: Optional FreeRTOS task parameter (unused).
 */
void UdpServer_Task(void *argument);

#ifdef __cplusplus
}
#endif

#endif /* UDP_SERVER_TASKS_H_ */
