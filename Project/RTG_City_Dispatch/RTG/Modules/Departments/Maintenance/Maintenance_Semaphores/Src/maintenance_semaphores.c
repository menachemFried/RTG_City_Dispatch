/**
 ******************************************************************************
 * @file           : maintenance_semaphores.c
 * @brief          : Template counting semaphore for waking Maintenance_DepartmentTask.
 ******************************************************************************
 */

/* Includes ------------------------------------------------------------------*/
#include "maintenance_semaphores.h"
#include "maintenance_def.h"

/* Private defines -----------------------------------------------------------*/

/* Private macros ------------------------------------------------------------*/

/* Private typedef -----------------------------------------------------------*/

/* Private constants ---------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

/* Private function prototypes -----------------------------------------------*/

/* Private functions ---------------------------------------------------------*/

/* Exported functions --------------------------------------------------------*/

static SemaphoreHandle_t maintenance_sem_handle = NULL;

bool Maintenance_Semaphore_Init(void)
{
    /* TODO: Call xSemaphoreCreateCounting(MAINTENANCE_SEM_MAX_COUNT, 0U). */
    return false;
}

SemaphoreHandle_t Maintenance_Semaphore_GetHandle(void)
{
    return maintenance_sem_handle;
}

