/**
 ******************************************************************************
 * @file           : fire_out_queue.c
 * @brief          : Template shared work queue passing events from Fire_DepartmentTask to workers.
 ******************************************************************************
 */

/* Includes ------------------------------------------------------------------*/
#include "fire_out_queue.h"
#include <stddef.h>
#include "fire_def.h"

/* Private defines -----------------------------------------------------------*/

/* Private macros ------------------------------------------------------------*/

/* Private typedef -----------------------------------------------------------*/

/* Private constants ---------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/
static QueueHandle_t fire_out_queue_handle = NULL;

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
    static bool initialized = false;

    if (initialized != false)
    {
        return false;
    }

    fire_out_queue_handle = xQueueCreate(FIRE_WORK_QUEUE_LEN, sizeof(CityEvent_Packet_t));
    configASSERT(fire_out_queue_handle != NULL);

    if (fire_out_queue_handle == NULL)
    {
        return false;
    }

    initialized = true;
    return initialized;
}

/**
 * @brief  Returns the handle of the shared Fire Out work queue.
 * @retval QueueHandle_t instance, or NULL if uninitialized.
 */
QueueHandle_t Fire_OutQueue_GetHandle(void)
{
    return fire_out_queue_handle;
}
