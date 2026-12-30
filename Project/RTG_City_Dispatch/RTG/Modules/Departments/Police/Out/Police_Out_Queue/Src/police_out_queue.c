/**
 ******************************************************************************
 * @file           : police_out_queue.c
 * @brief          : Template shared work queue passing events from Police_DepartmentTask to workers.
 ******************************************************************************
 */

/* Includes ------------------------------------------------------------------*/
#include "police_out_queue.h"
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
 * @brief  Allocates the single FIFO work queue holding POLICE_WORK_QUEUE_LEN
 *         CityEvent_Packet_t items consumed concurrently by the 3 worker tasks.
 * @retval true if allocated successfully, false on error or re-init.
 */
bool Police_OutQueue_Init(void)
{
    /* TODO: Guard double init, call xQueueCreate(POLICE_WORK_QUEUE_LEN, sizeof(CityEvent_Packet_t))
     *       + configASSERT. */
    return false;
}

/**
 * @brief  Returns the handle of the shared Police Out work queue.
 * @retval QueueHandle_t instance, or NULL if uninitialized.
 */
QueueHandle_t Police_OutQueue_GetHandle(void)
{
    /* TODO: Return static police_out_queue_handle. */
    return NULL;
}
