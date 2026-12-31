/**
 ******************************************************************************
 * @file           : ambulance_out_queue.c
 * @brief          : Template shared work queue passing events from Ambulance_DepartmentTask to workers.
 ******************************************************************************
 */

/* Includes ------------------------------------------------------------------*/
#include "ambulance_out_queue.h"
#include <stddef.h>
#include "ambulance_def.h"

/* Private defines -----------------------------------------------------------*/

/* Private macros ------------------------------------------------------------*/

/* Private typedef -----------------------------------------------------------*/

/* Private constants ---------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/
static QueueHandle_t ambulance_out_queue_handle = NULL;

/* Private function prototypes -----------------------------------------------*/

/* Private functions ---------------------------------------------------------*/

/* Exported functions --------------------------------------------------------*/
/**
 * @brief  Allocates the single FIFO work queue holding AMBULANCE_WORK_QUEUE_LEN
 *         CityEvent_Packet_t items consumed concurrently by the 3 worker tasks.
 * @retval true if allocated successfully, false on error or re-init.
 */
bool Ambulance_OutQueue_Init(void)
{
    static bool initialized = false;

    if (initialized != false)
    {
        return false;
    }

    ambulance_out_queue_handle = xQueueCreate(AMBULANCE_WORK_QUEUE_LEN, sizeof(CityEvent_Packet_t));
    configASSERT(ambulance_out_queue_handle != NULL);

    if (ambulance_out_queue_handle == NULL)
    {
        return false;
    }

    initialized = true;
    return initialized;
}

/**
 * @brief  Returns the handle of the shared Ambulance Out work queue.
 * @retval QueueHandle_t instance, or NULL if uninitialized.
 */
QueueHandle_t Ambulance_OutQueue_GetHandle(void)
{
    return ambulance_out_queue_handle;
}
