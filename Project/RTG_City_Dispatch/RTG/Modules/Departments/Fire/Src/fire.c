/**
 ******************************************************************************
 * @file           : fire.c
 * @brief          : Template public API for the Fire department module.
 ******************************************************************************
 */

/* Includes ------------------------------------------------------------------*/
#include "fire.h"
#include "fire_semaphores.h"
#include "fire_queues.h"
#include "fire_tasks.h"

/* Private defines -----------------------------------------------------------*/

/* Private macros ------------------------------------------------------------*/

/* Private typedef -----------------------------------------------------------*/

/* Private constants ---------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

/* Private function prototypes -----------------------------------------------*/

/* Private functions ---------------------------------------------------------*/

/* Exported functions --------------------------------------------------------*/

bool Fire_Init(void)
{
    /* TODO: Init order: Semaphore -> Queues -> Tasks. */
    return false;
}

bool Fire_SendEvent(const CityEvent_Packet_t *evt)
{
    /* TODO: Select queue via Fire_SevQueue_GetHandle(evt->severity),
     *       enqueue non-blocking, then xSemaphoreGive(fire_sem_handle). */
    (void)evt;
    return false;
}

