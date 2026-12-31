/**
 ******************************************************************************
 * @file           : maintenance_out_queue.c
 * @brief          : Template shared work queue passing events from Maintenance_DepartmentTask to workers.
 ******************************************************************************
 */

/* Includes ------------------------------------------------------------------*/
#include "maintenance_out_queue.h"
#include <stddef.h>
#include "maintenance_def.h"

/* Private defines -----------------------------------------------------------*/

/* Private macros ------------------------------------------------------------*/

/* Private typedef -----------------------------------------------------------*/

/* Private constants ---------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/
static QueueHandle_t maintenance_out_queue_handle = NULL;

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
    static bool initialized = false;

    if (initialized != false)
    {
        return false;
    }

    maintenance_out_queue_handle = xQueueCreate(MAINTENANCE_WORK_QUEUE_LEN, sizeof(CityEvent_Packet_t));
    configASSERT(maintenance_out_queue_handle != NULL);

    if (maintenance_out_queue_handle == NULL)
    {
        return false;
    }

    initialized = true;
    return initialized;
}

/**
 * @brief  Returns the handle of the shared Maintenance Out work queue.
 * @retval QueueHandle_t instance, or NULL if uninitialized.
 */
QueueHandle_t Maintenance_OutQueue_GetHandle(void)
{
    return maintenance_out_queue_handle;
}
