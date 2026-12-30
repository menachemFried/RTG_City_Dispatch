/**
 ******************************************************************************
 * @file           : police.c
 * @brief          : Template public API for the Police department module.
 ******************************************************************************
 */

/* Includes ------------------------------------------------------------------*/
#include "police.h"
#include "police_semaphores.h"
#include "police_queues.h"
#include "police_tasks.h"

/* Private defines -----------------------------------------------------------*/

/* Private macros ------------------------------------------------------------*/

/* Private typedef -----------------------------------------------------------*/

/* Private constants ---------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

/* Private function prototypes -----------------------------------------------*/

/* Private functions ---------------------------------------------------------*/

/* Exported functions --------------------------------------------------------*/

bool Police_Init(void)
{
    /* TODO: Init order: Semaphore -> Queues -> Tasks. */
    return false;
}

bool Police_SendEvent(const CityEvent_Packet_t *evt)
{
    /* TODO: Select queue via Police_SevQueue_GetHandle(evt->severity),
     *       enqueue non-blocking, then xSemaphoreGive(police_sem_handle). */
    (void)evt;
    return false;
}

