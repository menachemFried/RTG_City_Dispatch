/**
 ******************************************************************************
 * @file           : uart_rx_tasks.c
 * @brief          : Source file for UART RX and CLI command execution tasks.
 ******************************************************************************
 */

/* Includes ------------------------------------------------------------------*/


#include "uart_rx_tasks.h"

#include <stddef.h>
#include <string.h>

#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include "semphr.h"
#include "FreeRTOS_CLI.h"

#include "main.h"
#include "usart.h"
#include "rtg_main.h"
#include "uart_tx.h"
#include "uart_rx_def.h"
#include "uart_rx.h"
#include "uart_rx_queues.h"
#include "uart_rx_semaphores.h"

/* External variables --------------------------------------------------------*/

/* Private defines -----------------------------------------------------------*/

/* Private macros ------------------------------------------------------------*/

/* Private typedef -----------------------------------------------------------*/

/* Private constants ---------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

/* Private function prototypes -----------------------------------------------*/

/* Private functions ---------------------------------------------------------*/

/* Exported functions --------------------------------------------------------*/

/**
 * @brief  Creates UartRx_Task (higher priority, DMA + line editor) and
 *         UartRx_ProcessCmdTask (lower priority, FreeRTOS-Plus-CLI runner).
 * @retval true if both xTaskCreate() calls returned pdPASS, false otherwise.
 */
bool UartRx_Task_Init(void)
{
    /* TODO:
     * 1. Guard against double initialization (static bool initialized).
     * 2. Call xTaskCreate(UartRx_Task, UART_RX_TASK_NAME,
     *                     UART_RX_TASK_STACK_WORDS, NULL,
     *                     UART_RX_TASK_PRIORITY, NULL).
     * 3. Call xTaskCreate(UartRx_ProcessCmdTask, UART_RX_CMD_TASK_NAME,
     *                     UART_RX_CMD_TASK_STACK_WORDS, NULL,
     *                     UART_RX_CMD_TASK_PRIORITY, NULL).
     * 4. configASSERT() and return false if either task creation fails.
     * 5. Mark initialized = true and return true.
     */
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


    task_created = xTaskCreate(
    		UartRx_ProcessCmdTask,
			UART_RX_CMD_TASK_NAME,
			UART_RX_CMD_TASK_STACK_WORDS,
            NULL,
			UART_RX_CMD_TASK_PRIORITY,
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
    SemaphoreHandle_t rx_sem_handle = UartRx_Semaphore_GetHandle();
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

/**
 * @brief  CLI command execution task main loop.
 *         1. Validates the CLI command queue handle on startup.
 *         2. Blocks with 0% CPU on xQueueReceive(cmd_queue, cmd_str, portMAX_DELAY).
 *         3. Executes FreeRTOS_CLIProcessCommand() in a do..while loop until
 *            pdFALSE, sending non-empty chunks via UartTx_Send().
 *         4. Prints UART_RX_PROMPT when command execution completes.
 * @param  argument: Unused task parameter.
 */
void UartRx_ProcessCmdTask(void *argument)
{
    (void)argument;

    /* TODO:
     * Remember to #include <string.h>.
     *
     * 1. Fetch cmd_queue = UartRx_Queue_GetHandle().
     *    If (cmd_queue == NULL) { vTaskDelete(NULL); return; }
     * 2. char cmd_str[UART_RX_MAX_CMD_LEN];
     *    char *out_buf = FreeRTOS_CLIGetOutputBuffer();
     * 3. Infinite loop:
     *    if (xQueueReceive(cmd_queue, cmd_str, portMAX_DELAY) == pdPASS)
     *    {
     *        BaseType_t more_data;
     *        do
     *        {
     *            out_buf[0] = '\0';
     *            more_data = FreeRTOS_CLIProcessCommand(cmd_str, out_buf, configCOMMAND_INT_MAX_OUTPUT_SIZE);
     *            size_t out_len = strlen(out_buf);
     *            if (out_len > 0U)
     *            {
     *                (void)UartTx_Send(out_buf, (uint16_t)out_len);
     *            }
     *        } while (more_data != pdFALSE);
     *
     *        (void)UartTx_Send(UART_RX_PROMPT, (uint16_t)strlen(UART_RX_PROMPT));
     *    }
     */

	static UartRx_QueueMsg_t queue_cmd_msg = {0};

    BaseType_t xReturn = pdTRUE;

    /* Validate required handles once at task startup */
    QueueHandle_t cmd_queue_handle = UartRx_Queue_GetHandle();
    char *cli_out_buff = FreeRTOS_CLIGetOutputBuffer();

    if ((cmd_queue_handle == NULL) || (cli_out_buff == NULL))
    {
        vTaskDelete(NULL);
        return;
    }


    while(1)
    {
		/* pop message from queue */
    	xReturn = xQueueReceive(cmd_queue_handle, &queue_cmd_msg, portMAX_DELAY );

		if(xReturn == pdPASS)
		{
			if(queue_cmd_msg.cmd == UART_RX_CMD_COMMAND)
			{

		        /* Pass the received command to the command interpreter.  The
		         * command interpreter is called repeatedly until it returns
		         * pdFALSE	(indicating there is no more output) as it might
		         * generate more than one string. */
                do
                {
                    /* Clear first byte so empty responses never re-print stale text */
                    cli_out_buff[0] = '\0';

                    /* Get the next output string from the command interpreter */
                    xReturn = FreeRTOS_CLIProcessCommand(queue_cmd_msg.data,
                                                         cli_out_buff,
                                                         configCOMMAND_INT_MAX_OUTPUT_SIZE);

                    /* Write non-empty output to the UART */
                    if (cli_out_buff[0] != '\0')
                    {
                        RTG_PRINTF("%s", cli_out_buff);
                    }
                } while (xReturn != pdFALSE);

                /* Print interactive prompt when command output completes */
                RTG_PRINTF("%s", UART_RX_PROMPT);

			}
		}
    }

    vTaskDelete(NULL);
}
