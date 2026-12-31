/**
 ******************************************************************************
 * @file           : uart_rx_out_queue.c
 * @brief          : Source file for UART RX / CLI command queue management.
 ******************************************************************************
 */

/* Includes ------------------------------------------------------------------*/
#include "uart_rx_out_queue.h"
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
 * @brief  Creates the FreeRTOS command queue holding UartRx_QueueMsg_t items
 *         passed by copy.
 * @retval true if allocated successfully, false on heap exhaustion or re-init.
 */
bool UartRx_OutQueue_Init(void)
{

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
QueueHandle_t UartRx_OutQueue_GetHandle(void)
{
    /* Return the CLI command queue handle */
    return uart_rx_cmd_queue_handle;
}
