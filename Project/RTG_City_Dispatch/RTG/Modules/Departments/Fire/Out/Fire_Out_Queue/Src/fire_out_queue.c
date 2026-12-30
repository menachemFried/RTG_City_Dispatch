/**
 ******************************************************************************
 * @file           : fire_out_queue.c
 * @brief          : Template shared work queue passing events from Fire_DepartmentTask to workers.
 ******************************************************************************
 */

/* Includes ------------------------------------------------------------------*/
#include "fire_out_queue.h"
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
 * @brief  Allocates the single FIFO work queue holding FIRE_WORK_QUEUE_LEN
 *         CityEvent_Packet_t items consumed concurrently by the 3 worker tasks.
 * @retval true if allocated successfully, false on error or re-init.
 */
bool Fire_OutQueue_Init(void)
{
    /* TODO: Guard double init, call xQueueCreate(FIRE_WORK_QUEUE_LEN, sizeof(CityEvent_Packet_t))
     *       + configASSERT. */
    return false;
}

/**
 * @brief  Returns the handle of the shared Fire Out work queue.
 * @retval QueueHandle_t instance, or NULL if uninitialized.
 */
QueueHandle_t Fire_OutQueue_GetHandle(void)
{
    /* TODO: Return static fire_out_queue_handle. */
    return NULL;
}
