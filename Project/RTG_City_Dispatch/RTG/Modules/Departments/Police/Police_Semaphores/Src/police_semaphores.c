/**
 ******************************************************************************
 * @file           : police_semaphores.c
 * @brief          : Template counting semaphore for waking Police_DepartmentTask.
 ******************************************************************************
 */

/* Includes ------------------------------------------------------------------*/
#include "police_semaphores.h"
#include "police_def.h"

/* Private defines -----------------------------------------------------------*/

/* Private macros ------------------------------------------------------------*/

/* Private typedef -----------------------------------------------------------*/

/* Private constants ---------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

/* Private function prototypes -----------------------------------------------*/

/* Private functions ---------------------------------------------------------*/

/* Exported functions --------------------------------------------------------*/

static SemaphoreHandle_t police_sem_handle = NULL;

bool Police_Semaphore_Init(void)
{
    /* TODO: Call xSemaphoreCreateCounting(POLICE_SEM_MAX_COUNT, 0U). */
    return false;
}

SemaphoreHandle_t Police_Semaphore_GetHandle(void)
{
    return police_sem_handle;
}

