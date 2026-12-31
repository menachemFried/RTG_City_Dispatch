/**
 ******************************************************************************
 * @file           : dispatcher_in_queue.h
 * @brief          : Single input queue receiving validated events from UdpServer into Dispatcher.
 ******************************************************************************
 */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef DISPATCHER_IN_QUEUE_H_
#define DISPATCHER_IN_QUEUE_H_

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include <stdbool.h>
#include "FreeRTOS.h"
#include "queue.h"

/* Exported defines ----------------------------------------------------------*/

/* Exported macros -----------------------------------------------------------*/

/* Exported types ------------------------------------------------------------*/

/* Exported constants --------------------------------------------------------*/

/* Exported variables --------------------------------------------------------*/

/* Exported functions prototypes ---------------------------------------------*/
/**
 * @brief  Creates the single Dispatcher In queue holding DISPATCHER_RX_QUEUE_LEN
 *         CityEvent_Packet_t items passed by copy from UdpServer.
 * @retval true if created successfully, false on heap exhaustion or re-init.
 */
bool Dispatcher_InQueue_Init(void);

/**
 * @brief  Returns the handle of the Dispatcher In queue.
 * @retval QueueHandle_t instance, or NULL if uninitialized.
 */
QueueHandle_t Dispatcher_InQueue_GetHandle(void);

#ifdef __cplusplus
}
#endif

#endif /* DISPATCHER_IN_QUEUE_H_ */
