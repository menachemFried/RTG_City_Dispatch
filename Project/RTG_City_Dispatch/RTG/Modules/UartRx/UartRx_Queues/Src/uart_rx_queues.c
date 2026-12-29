/**
 ******************************************************************************
 * @file           : uart_rx_queues.c
 * @brief          : Source file for UART RX / CLI command queue management.
 ******************************************************************************
 */

/* Includes ------------------------------------------------------------------*/
#include "uart_rx_queues.h"
#include <stddef.h>
#include "uart_rx_def.h"

/* Private defines -----------------------------------------------------------*/

/* Private macros ------------------------------------------------------------*/

/* Private typedef -----------------------------------------------------------*/

/* Private constants ---------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

/* Declare static CLI command queue handle */
static QueueHandle_t uart_rx_cmd_queue_handle = NULL;


/* Private function prototypes -----------------------------------------------*/

/* Private functions ---------------------------------------------------------*/

/* Exported functions --------------------------------------------------------*/

/**
 * @brief  Creates the FreeRTOS command queue holding null-terminated CLI
 *         command strings passed by copy (UART_RX_MAX_CMD_LEN bytes per item).
 * @retval true if allocated successfully, false on heap exhaustion or re-init.
 */
bool UartRx_Queue_Init(void)
{
    /* TODO:
     * 1. Guard against double initialization (static bool initialized).
     * 2. Allocate uart_rx_cmd_queue = xQueueCreate(UART_RX_CMD_QUEUE_LEN, UART_RX_MAX_CMD_LEN).
     * 3. configASSERT(uart_rx_cmd_queue != NULL) and return false if NULL.
     * 4. Mark initialized = true and return true.
     */
	static bool initialized = false;

    if (initialized != false)
    {
        return false;
    }

    uart_rx_cmd_queue_handle = xQueueCreate(UART_RX_CMD_QUEUE_LEN, sizeof(UartRx_QueueMsg_t));

    configASSERT(uart_rx_cmd_queue_handle != NULL);

    if (uart_rx_cmd_queue_handle == NULL)
    {
        return false;
    }

    initialized = true;
    return initialized;
}

/**
 * @brief  Returns the CLI command queue handle to producer and consumer tasks.
 * @retval QueueHandle_t instance, or NULL if uninitialized.
 */
QueueHandle_t UartRx_Queue_GetHandle(void)
{
    /* Return uart_rx_cmd_queue. */
    return uart_rx_cmd_queue_handle;
}
