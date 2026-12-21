/**
 ******************************************************************************
 * @file           : uart_tx_semaphores.c
 * @brief          : Source file for UART TX semaphores management.
 ******************************************************************************
 */

/* Includes ------------------------------------------------------------------*/
#include "uart_tx_semaphores.h"

/* Private defines -----------------------------------------------------------*/

/* Private macros ------------------------------------------------------------*/

/* Private typedef -----------------------------------------------------------*/

/* Private constants ---------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

// Create storage for a pointer to a semaphore
SemaphoreHandle_t semPtr = NULL;


/* Private function prototypes -----------------------------------------------*/

/* Private functions ---------------------------------------------------------*/

/* Exported functions --------------------------------------------------------*/
bool UartTxSemaphores_Init(void)
{
    /* TODO: Create the UART TX DMA binary semaphore and validate the handle */

	// Create a semaphore using the FreeRTOS Heap
	semPtr = xSemaphoreCreateBinary();

    // Ensure the pointer is valid (semaphore created successfully)
	configASSERT(semPtr != NULL);

	if(semPtr == NULL)
	{
		return false;
	}

    return true;
}

SemaphoreHandle_t UartTxSemaphore_GetHandle(void)
{
	    return semPtr;
}
