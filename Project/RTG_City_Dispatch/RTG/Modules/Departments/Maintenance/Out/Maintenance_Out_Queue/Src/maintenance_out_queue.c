/**
 ******************************************************************************
 * @file           : maintenance_out_queue.c
 * @brief          : Template shared work queue passing events from Maintenance_DepartmentTask to workers.
 ******************************************************************************
 */

/* Includes ------------------------------------------------------------------*/
#include "maintenance_out_queue.h"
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
 * @brief  Allocates the single FIFO work queue holding MAINTENANCE_WORK_QUEUE_LEN
 *         CityEvent_Packet_t items consumed concurrently by the 3 worker tasks.
 * @retval true if allocated successfully, false on error or re-init.
 */
bool Maintenance_OutQueue_Init(void)
{
    /* TODO: Guard double init, call xQueueCreate(MAINTENANCE_WORK_QUEUE_LEN, sizeof(CityEvent_Packet_t))
     *       + configASSERT. */
    return false;
}

/**
 * @brief  Returns the handle of the shared Maintenance Out work queue.
 * @retval QueueHandle_t instance, or NULL if uninitialized.
 */
QueueHandle_t Maintenance_OutQueue_GetHandle(void)
{
    /* TODO: Return static maintenance_out_queue_handle. */
    return NULL;
}
