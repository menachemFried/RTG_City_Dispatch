/**
 ******************************************************************************
 * @file           : police_out_queue.c
 * @brief          : Template shared work queue passing events from Police_DepartmentTask to workers.
 ******************************************************************************
 */

/* Includes ------------------------------------------------------------------*/
#include "police_out_queue.h"
#include <stddef.h>
#include "police_def.h"

/* Private defines -----------------------------------------------------------*/

/* Private macros ------------------------------------------------------------*/

/* Private typedef -----------------------------------------------------------*/

/* Private constants ---------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/
static QueueHandle_t police_out_queue_handle = NULL;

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
    static bool initialized = false;

    if (initialized != false)
    {
        return false;
    }

    police_out_queue_handle = xQueueCreate(POLICE_WORK_QUEUE_LEN, sizeof(CityEvent_Packet_t));
    configASSERT(police_out_queue_handle != NULL);

    if (police_out_queue_handle == NULL)
    {
        return false;
    }

    initialized = true;
    return initialized;
}

/**
 * @brief  Returns the handle of the shared Police Out work queue.
 * @retval QueueHandle_t instance, or NULL if uninitialized.
 */
QueueHandle_t Police_OutQueue_GetHandle(void)
{
    return police_out_queue_handle;
}
