/**
 ******************************************************************************
 * @file           : uart_rx_task.c
 * @brief          : Core UART RX DMA & CLI line-editor task.
 ******************************************************************************
 */

/* Includes ------------------------------------------------------------------*/
#include "uart_rx_task.h"
#include <stddef.h>
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"
#include "usart.h"
#include "uart_rx_def.h"
#include "uart_rx.h"
#include "uart_rx_in_semaphore.h"

/* Private defines -----------------------------------------------------------*/

/* Private macros ------------------------------------------------------------*/

/* Private typedef -----------------------------------------------------------*/

/* Private constants ---------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

/* Private function prototypes -----------------------------------------------*/

/* Private functions ---------------------------------------------------------*/

/* Exported functions --------------------------------------------------------*/
/**
 * @brief  Creates UartRx_Task (higher priority, DMA + line editor).
 *         Note: UartRx_ProcessCmdTask is created separately by UartRx_CmdTask_Init().
 * @retval true if xTaskCreate() returned pdPASS, false on error or re-init.
 */
bool UartRx_Task_Init(void)
{
    static bool initialized = false;

    if (initialized != false)
    {
        return false;
    }

    BaseType_t task_created = xTaskCreate(
        UartRx_Task,
        UART_RX_TASK_NAME,
        UART_RX_TASK_STACK_WORDS,
        NULL,
        UART_RX_TASK_PRIORITY,
        NULL);

    configASSERT(task_created == pdPASS);

    if (task_created != pdPASS)
    {
        return false;
    }

    initialized = true;
    return initialized;
}

/**
 * @brief  UART RX DMA & line-editor task main loop.
 *         1. Validates the RX binary semaphore handle on startup.
 *         2. Blocks with 0% CPU on xSemaphoreTake(rx_sem, portMAX_DELAY).
 *         3. Calls UartRx_ProcessDmaBuffer() whenever DMA RX signals new data.
 *            Completed lines are pushed non-blocking to the CLI command queue.
 * @param  argument: Unused task parameter.
 */
void UartRx_Task(void *argument)
{
    (void)argument;

    /* Validate required handle once at task startup */
    SemaphoreHandle_t rx_sem_handle = UartRx_InSemaphore_GetHandle();
    if (rx_sem_handle == NULL)
    {
        vTaskDelete(NULL);
        return;
    }


    /* Compute queue-wait budget once from CubeMX-configured USART3 baud rate */
    uint32_t queue_wait_ms = (huart3.Init.BaudRate > 0U)
                             ? UART_RX_QUEUE_WAIT_MS(huart3.Init.BaudRate)
                             : 0UL;
    TickType_t queue_wait_ticks = pdMS_TO_TICKS(queue_wait_ms);

    while(1)
    {
        /* Block task until HAL_UARTEx_RxEventCallback gives the semaphore */
        if (xSemaphoreTake(rx_sem_handle, portMAX_DELAY) == pdTRUE)
        {
            /* Read live DMA NDTR once per wakeup (counts down from buffer size) */
            size_t current_pos = UART_RX_DMA_BUFF_SIZE - __HAL_DMA_GET_COUNTER(&hdma_usart3_rx);

            /* Normalize NDTR == 0 (exact wrap point) to index 0 */
            if (current_pos >= UART_RX_DMA_BUFF_SIZE)
            {
                current_pos = 0U;
            }

            /* Process only when new bytes arrived since the last read */
            if (current_pos != last_dma_read_pos)
            {
                /* Compute one shared queue-wait deadline for this entire DMA wakeup */
                TickType_t wait_deadline_tick = xTaskGetTickCount() + queue_wait_ticks;

                /* Invalidate D-Cache so CPU reads fresh bytes written by DMA to SRAM */
                SCB_InvalidateDCache_by_Addr((uint32_t *)uart_rx_dma_buff, (int32_t)UART_RX_DMA_BUFF_SIZE);

                size_t old_pos = last_dma_read_pos;
                if (current_pos > old_pos)
                {
                    /* Linear read: new data is in a single contiguous block */
                    size_t new_data_len = current_pos - old_pos;
                    UartRx_ProcessData(&uart_rx_dma_buff[old_pos], (uint16_t)new_data_len, wait_deadline_tick);
                }
                else
                {
                    /* Wrap-around read: tail of buffer, then head from index 0 */
                    size_t new_data_len_part1 = UART_RX_DMA_BUFF_SIZE - old_pos;
                    UartRx_ProcessData(&uart_rx_dma_buff[old_pos], (uint16_t)new_data_len_part1, wait_deadline_tick);

                    if (current_pos > 0U)
                    {
                        UartRx_ProcessData(uart_rx_dma_buff, (uint16_t)current_pos, wait_deadline_tick);
                    }
                }

                /* Update read cursor only if an error ISR did not reset it to 0 meanwhile */
                taskENTER_CRITICAL();
                if (last_dma_read_pos == old_pos)
                {
                    last_dma_read_pos = current_pos;
                }
                taskEXIT_CRITICAL();
            }
        }
    }

    vTaskDelete(NULL);
}
