/**
 ******************************************************************************
 * @file           : fire_semaphores.c
 * @brief          : Template counting semaphore for waking Fire_DepartmentTask.
 ******************************************************************************
 */

/* Includes ------------------------------------------------------------------*/
#include "fire_semaphores.h"
#include "fire_def.h"

/* Private defines -----------------------------------------------------------*/

/* Private macros ------------------------------------------------------------*/

/* Private typedef -----------------------------------------------------------*/

/* Private constants ---------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

/* Private function prototypes -----------------------------------------------*/

/* Private functions ---------------------------------------------------------*/

/* Exported functions --------------------------------------------------------*/

static SemaphoreHandle_t fire_sem_handle = NULL;

bool Fire_Semaphore_Init(void)
{
    /* TODO: Call xSemaphoreCreateCounting(FIRE_SEM_MAX_COUNT, 0U). */
    return false;
}

SemaphoreHandle_t Fire_Semaphore_GetHandle(void)
{
    return fire_sem_handle;
}

