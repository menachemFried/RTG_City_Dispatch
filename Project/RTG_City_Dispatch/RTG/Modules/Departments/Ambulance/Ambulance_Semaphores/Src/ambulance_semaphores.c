/**
 ******************************************************************************
 * @file           : ambulance_semaphores.c
 * @brief          : Template counting semaphore for waking Ambulance_DepartmentTask.
 ******************************************************************************
 */

/* Includes ------------------------------------------------------------------*/
#include "ambulance_semaphores.h"
#include "ambulance_def.h"

/* Private defines -----------------------------------------------------------*/

/* Private macros ------------------------------------------------------------*/

/* Private typedef -----------------------------------------------------------*/

/* Private constants ---------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

/* Private function prototypes -----------------------------------------------*/

/* Private functions ---------------------------------------------------------*/

/* Exported functions --------------------------------------------------------*/

static SemaphoreHandle_t ambulance_sem_handle = NULL;

bool Ambulance_Semaphore_Init(void)
{
    /* TODO: Call xSemaphoreCreateCounting(AMBULANCE_SEM_MAX_COUNT, 0U). */
    return false;
}

SemaphoreHandle_t Ambulance_Semaphore_GetHandle(void)
{
    return ambulance_sem_handle;
}

