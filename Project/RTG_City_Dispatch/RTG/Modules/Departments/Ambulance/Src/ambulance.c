/**
 ******************************************************************************
 * @file           : ambulance.c
 * @brief          : Template public API for the Ambulance department module.
 ******************************************************************************
 */

/* Includes ------------------------------------------------------------------*/
#include "ambulance.h"
#include "ambulance_semaphores.h"
#include "ambulance_queues.h"
#include "ambulance_tasks.h"

/* Private defines -----------------------------------------------------------*/

/* Private macros ------------------------------------------------------------*/

/* Private typedef -----------------------------------------------------------*/

/* Private constants ---------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

/* Private function prototypes -----------------------------------------------*/

/* Private functions ---------------------------------------------------------*/

/* Exported functions --------------------------------------------------------*/

bool Ambulance_Init(void)
{
    /* TODO: Init order: Semaphore -> Queues -> Tasks. */
    return false;
}

bool Ambulance_SendEvent(const CityEvent_Packet_t *evt)
{
    /* TODO: Select queue via Ambulance_SevQueue_GetHandle(evt->severity),
     *       enqueue non-blocking, then xSemaphoreGive(ambulance_sem_handle). */
    (void)evt;
    return false;
}

