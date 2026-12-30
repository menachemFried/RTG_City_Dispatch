/**
 ******************************************************************************
 * @file           : uart_rx_cmd_task.c
 * @brief          : Out FreeRTOS-Plus-CLI command execution task consuming the CLI command queue.
 ******************************************************************************
 */

/* Includes ------------------------------------------------------------------*/
#include "uart_rx_cmd_task.h"
#include <stddef.h>
#include <string.h>
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include "FreeRTOS_CLI.h"
#include "rtg_main.h"
#include "uart_rx_def.h"
#include "uart_rx_out_queue.h"

/* Private defines -----------------------------------------------------------*/

/* Private macros ------------------------------------------------------------*/

/* Private typedef -----------------------------------------------------------*/

/* Private constants ---------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

/* Private function prototypes -----------------------------------------------*/

/* Private functions ---------------------------------------------------------*/

/* Exported functions --------------------------------------------------------*/
/**
 * @brief  Creates UartRx_ProcessCmdTask (lower priority, FreeRTOS-Plus-CLI runner).
 * @retval true if xTaskCreate() returned pdPASS, false on error or re-init.
 */
bool UartRx_CmdTask_Init(void)
{
    static bool initialized = false;

    if (initialized != false)
    {
        return false;
    }

    BaseType_t task_created = xTaskCreate(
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
