/**
 ******************************************************************************
 * @file           : uart_tx_out_semaphore.c
 * @brief          : Source file for UART TX semaphores management.
 ******************************************************************************
 */

/* Includes ------------------------------------------------------------------*/
#include <stddef.h>
#include "uart_tx_out_semaphore.h"

/* Private defines -----------------------------------------------------------*/

/* Private macros ------------------------------------------------------------*/

/* Private typedef -----------------------------------------------------------*/

/* Private constants ---------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

// Create storage for a pointer to a semaphore
static SemaphoreHandle_t uart_tx_sem = NULL;


/* Private function prototypes -----------------------------------------------*/

/* Private functions ---------------------------------------------------------*/

/* Exported functions --------------------------------------------------------*/

/**
 * @brief  Creates the binary semaphore signaled by HAL_UART_TxCpltCallback.
 *         Note: xSemaphoreCreateBinary() initializes the semaphore in the
 *         empty (taken) state so the first xSemaphoreTake() blocks until ISR.
 * @retval true if allocated successfully, false otherwise.
 */
bool UartTx_OutSemaphore_Init(void)
{
	static bool initialized = false;

    if (initialized != false)
    {
        return false;
    }

    uart_tx_sem = xSemaphoreCreateBinary();
    configASSERT(uart_tx_sem != NULL);

    if (uart_tx_sem == NULL)
    {
        return false;
    }

    initialized = true;
    return initialized;
}

/**
 * @brief  Returns the DMA TX completion binary semaphore handle.
 * @retval SemaphoreHandle_t instance.
 */
SemaphoreHandle_t UartTx_OutSemaphore_GetHandle(void)
{
    return uart_tx_sem;
}
