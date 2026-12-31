/**
 ******************************************************************************
 * @file           : uart_rx_in_semaphore.c
 * @brief          : Source file for UART RX semaphores management.
 ******************************************************************************
 */

/* Includes ------------------------------------------------------------------*/
#include "uart_rx_in_semaphore.h"
#include <stddef.h>

/* Private defines -----------------------------------------------------------*/

/* Private macros ------------------------------------------------------------*/

/* Private typedef -----------------------------------------------------------*/

/* Private constants ---------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

/* Storage for the UART RX event binary semaphore handle */
static SemaphoreHandle_t uart_rx_sem = NULL;


/* Private function prototypes -----------------------------------------------*/

/* Private functions ---------------------------------------------------------*/

/* Exported functions --------------------------------------------------------*/

/**
 * @brief  Creates the binary semaphore signaled by HAL_UARTEx_RxEventCallback()
 *         when new DMA RX data arrives.
 *         Note: xSemaphoreCreateBinary() initializes the semaphore in the
 *         empty (taken) state so UartRx_Task blocks until the first RX event.
 * @retval true if allocated successfully, false on allocation failure or re-init.
 */
bool UartRx_InSemaphore_Init(void)
{
    static bool initialized = false;

    if (initialized != false)
    {
        return false;
    }

    uart_rx_sem = xSemaphoreCreateBinary();
    configASSERT(uart_rx_sem != NULL);

    if (uart_rx_sem == NULL)
    {
        return false;
    }

    initialized = true;
    return initialized;
}

/**
 * @brief  Returns the UART RX event binary semaphore handle.
 * @retval SemaphoreHandle_t instance, or NULL if not initialized.
 */
SemaphoreHandle_t UartRx_InSemaphore_GetHandle(void)
{
    return uart_rx_sem;
}
