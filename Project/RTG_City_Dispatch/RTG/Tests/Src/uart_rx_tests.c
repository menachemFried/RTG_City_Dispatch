/**
 ******************************************************************************
 * @file           : uart_rx_tests.c
 * @brief          : On-target TDD test suite for UartRx (Circular DMA +
 *                   D-Cache coherency + line editor + UartRx_QueueMsg_t queue +
 *                   UartRx_ProcessCmdTask + FreeRTOS-Plus-CLI).
 *
 * Test Progression (TDD):
 *   1. Test_1_Init                        - UartRx_Init() succeeds & guards re-init.
 *   2. Test_2_SemaphoreInit               - Binary semaphore exists, starts empty,
 *                                           and guards re-init.
 *   3. Test_3_QueueInit                   - Command queue exists, starts empty,
 *                                           capacity matches UART_RX_CMD_QUEUE_LEN,
 *                                           and guards re-init.
 *   4. Test_4_CommandsRegistration        - "stats", "net", "test" registered &
 *                                           guards re-init.
 *   5. Test_5_StartDmaConfig              - Circular DMA active, 32B-aligned M0AR,
 *                                           valid NDTR, restart resets NDTR.
 *   6. Test_6_TasksCreatedAndBlocked      - UartRxTask & CliCmdTask exist, block,
 *                                           UartRxTask priority > CliCmdTask,
 *                                           and UartRx_Task_Init() guards re-init.
 *   7. Test_7_RxEventCallback             - NULL/wrong USART ignored; USART3 gives
 *                                           the RX binary semaphore.
 *   8. Test_8_ErrorCallbackRecovery       - NULL/wrong USART ignored; USART3 error
 *                                           re-arms Circular DMA RX.
 *   9. Test_9_ProcessCharAndLineEditing   - Invalid args, no echo, control-byte
 *                                           filtering, BS/DEL, and underflow guard.
 *  10. Test_10_ProcessDataCliCommands     - Async execution via cmd_queue and
 *                                           CliCmdTask for "stats", "net", "test",
 *                                           unknown cmd, and "help" ('\r\n' & '\n').
 *  11. Test_11_MaxLenClampAndQueueFull    - Enforces UART_RX_MAX_CMD_LEN - 1 clamp
 *                                           and non-blocking push when queue full.
 *  12. Test_12_DmaBufferLinearAndWrap     - Simulated DMA linear read, idle no-op,
 *                                           D-Cache invalidation, and circular
 *                                           wrap-around through UartRx_Task.
 *  13. Test_13_QueueWaitBudgetBurst       - Verifies multiple '\n' commands in
 *                                           one wakeup share a single deadline
 *                                           budget derived from USART3 baud rate.
 ******************************************************************************
 */

/* Includes ------------------------------------------------------------------*/
#include "uart_rx_tests.h"
#include <stdio.h>
#include <string.h>
#include "main.h"
#include "usart.h"
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include "semphr.h"
#include "FreeRTOS_CLI.h"
#include "uart_tx.h"
#include "uart_tx_def.h"
#include "uart_tx_in_queue.h"
#include "uart_rx.h"
#include "uart_rx_def.h"
#include "uart_rx_callback.h"
#include "cli_commands.h"
#include "uart_rx_out_queue.h"
#include "uart_rx_in_semaphore.h"
#include "uart_rx_task.h"
#include "uart_rx_cmd_task.h"

/* Private defines -----------------------------------------------------------*/
#define TEST_RUNNER_STACK_WORDS        (768U)
#define TEST_RUNNER_PRIORITY           (tskIDLE_PRIORITY + 3U)
#define CAPTURE_BUF_SIZE               (640U)
#define HELP_BUF_SIZE                  (640U)
#define CMD_TASK_SETTLE_MS             (20U)

#ifdef UART_RX_PROMPT
#define TEST_CLI_PROMPT                UART_RX_PROMPT
#else
#define TEST_CLI_PROMPT                "> "
#endif

/* Private variables ---------------------------------------------------------*/
static bool          s_uart_rx_init_result = false;
static char          s_capture_buf[CAPTURE_BUF_SIZE];
static size_t        s_capture_len         = 0U;
static TaskHandle_t  s_captured_tx_task    = NULL;
static QueueHandle_t s_captured_tx_queue_handle   = NULL;

/* Private function prototypes -----------------------------------------------*/
static void   UartRx_TestRunnerTask(void *argument);
static void   PrintRawBlocking(const char *str);
static bool   WaitForUartTxIdle(uint32_t timeout_ms);
static void   WaitForCmdQueueDrain(uint32_t timeout_ms);
static bool   CaptureTxBegin(void);
static size_t CaptureTxEnd(void);
static void   FeedBytes(const char *str);
static bool   CheckCliCommand(const char *input,
                              const char *expected_in_resp,
                              const char *label);

static bool Test_1_Init(void);
static bool Test_2_SemaphoreInit(void);
static bool Test_3_QueueInit(void);
static bool Test_4_CommandsRegistration(void);
static bool Test_5_StartDmaConfig(void);
static bool Test_6_TasksCreatedAndBlocked(void);
static bool Test_7_RxEventCallback(void);
static bool Test_8_ErrorCallbackRecovery(void);
static bool Test_9_ProcessCharAndLineEditing(void);
static bool Test_10_ProcessDataCliCommands(void);
static bool Test_11_MaxLenClampAndQueueFull(void);
static bool Test_12_DmaBufferLinearAndWrap(void);
static bool Test_13_QueueWaitBudgetBurst(void);

/* Exported functions --------------------------------------------------------*/
bool UartRxTests_Setup(bool uart_rx_init_ok)
{
    s_uart_rx_init_result = uart_rx_init_ok;

    BaseType_t rc = xTaskCreate(
        UartRx_TestRunnerTask,
        "UartRxTest",
        TEST_RUNNER_STACK_WORDS,
        NULL,
        TEST_RUNNER_PRIORITY,
        NULL);

    return (rc == pdPASS);
}

/* Private functions ---------------------------------------------------------*/

static void PrintRawBlocking(const char *str)
{
    if (str == NULL)
    {
        return;
    }
    uint16_t len = (uint16_t)strlen(str);
    if (len > 0U)
    {
        (void)HAL_UART_Transmit(&huart3, (const uint8_t *)str, len, 500U);
    }
}

static bool WaitForUartTxIdle(uint32_t timeout_ms)
{
    uint32_t elapsed_ms = 0U;
    uint32_t steady_ready_ms = 0U;

    while (elapsed_ms < timeout_ms)
    {
        if (huart3.gState == HAL_UART_STATE_READY)
        {
            steady_ready_ms++;
            if (steady_ready_ms >= 15U)
            {
                return (huart3.ErrorCode == HAL_UART_ERROR_NONE);
            }
        }
        else
        {
            steady_ready_ms = 0U;
        }

        vTaskDelay(pdMS_TO_TICKS(1U));
        elapsed_ms++;
    }

    return false;
}

/**
 * @brief  Yields so lower-priority CliCmdTask can dequeue the command and push
 *         its response chunks into the TX queue before CaptureTxEnd() inspects it.
 */
static void WaitForCmdQueueDrain(uint32_t timeout_ms)
{
    QueueHandle_t cmd_queue_handle = UartRx_OutQueue_GetHandle();
    if (cmd_queue_handle == NULL)
    {
        return;
    }

    uint32_t elapsed_ms = 0U;
    while ((uxQueueMessagesWaiting(cmd_queue_handle) > 0U) && (elapsed_ms < timeout_ms))
    {
        vTaskDelay(pdMS_TO_TICKS(1U));
        elapsed_ms++;
    }

    /* Extra settle delay so CliCmdTask finishes calling RTG_PRINTF / UartTx_Send */
    vTaskDelay(pdMS_TO_TICKS(CMD_TASK_SETTLE_MS));
}

/**
 * @brief  Suspends UartTxTask so subsequent UartTx_Send() calls stay in the
 *         TX queue for deterministic byte-level inspection.
 *         Caller MUST keep queued chunks below UART_TX_QUEUE_LEN (32).
 */
static bool CaptureTxBegin(void)
{
    (void)WaitForUartTxIdle(500U);

    s_captured_tx_queue_handle = UartTx_InQueue_GetHandle();
    s_captured_tx_task  = xTaskGetHandle(UART_TX_TASK_NAME);

    s_capture_len = 0U;
    s_capture_buf[0] = '\0';

    if ((s_captured_tx_queue_handle == NULL) || (s_captured_tx_task == NULL))
    {
        return false;
    }

    vTaskSuspend(s_captured_tx_task);

    /* Ensure no stale items are waiting before the call under test */
    UartTx_QueueMsg_t stale;
    while (xQueueReceive(s_captured_tx_queue_handle, &stale, 0U) == pdTRUE)
    {
    }

    return true;
}

/**
 * @brief  Drains captured TX queue payloads into s_capture_buf and resumes
 *         UartTxTask immediately.
 */
static size_t CaptureTxEnd(void)
{
    UartTx_QueueMsg_t msg;

    if (s_captured_tx_queue_handle != NULL)
    {
        while (xQueueReceive(s_captured_tx_queue_handle, &msg, 0U) == pdTRUE)
        {
            if ((msg.cmd == UART_TX_CMD_PRINT) && (msg.len > 0U))
            {
                size_t avail = (CAPTURE_BUF_SIZE - 1U) - s_capture_len;
                size_t copy_len = (msg.len < avail) ? (size_t)msg.len : avail;
                if (copy_len > 0U)
                {
                    memcpy(&s_capture_buf[s_capture_len], msg.data, copy_len);
                    s_capture_len += copy_len;
                }
            }
        }
    }

    s_capture_buf[s_capture_len] = '\0';

    if (s_captured_tx_task != NULL)
    {
        vTaskResume(s_captured_tx_task);
        s_captured_tx_task = NULL;
    }

    return s_capture_len;
}

static void FeedBytes(const char *str)
{
    if (str != NULL)
    {
        UartRx_ProcessData((const uint8_t *)str, (uint16_t)strlen(str), xTaskGetTickCount());
    }
}

static bool CheckCliCommand(const char *input,
                            const char *expected_in_resp,
                            const char *label)
{
    if (!CaptureTxBegin())
    {
        PrintRawBlocking("  -> FAIL (TX queue/task handle unavailable)\r\n");
        return false;
    }

    FeedBytes(input);
    WaitForCmdQueueDrain(100U);
    (void)CaptureTxEnd();

    bool has_resp    = (strstr(s_capture_buf, expected_in_resp) != NULL);
    bool has_prompt  = (strstr(s_capture_buf, TEST_CLI_PROMPT) != NULL);

    if (!has_resp || !has_prompt)
    {
        char report[160];
        snprintf(report, sizeof(report),
                 "  -> FAIL [%s]: expected '%s' + '%s'\r\n",
                 label,
                 expected_in_resp,
                 TEST_CLI_PROMPT);
        PrintRawBlocking(report);
        return false;
    }

    return true;
}

static bool Test_1_Init(void)
{
    PrintRawBlocking("\r\n[TEST 1] UartRx_Init() & double-init guard ... ");

    if (!s_uart_rx_init_result)
    {
        PrintRawBlocking("FAIL (UartRx_Init returned false)\r\n");
        return false;
    }

    if (UartRx_Init() != false)
    {
        PrintRawBlocking("FAIL (Second UartRx_Init call was not rejected)\r\n");
        return false;
    }

    PrintRawBlocking("PASS\r\n");
    return true;
}

static bool Test_2_SemaphoreInit(void)
{
    PrintRawBlocking("[TEST 2] UartRx_InSemaphore_Init() & GetHandle() ... ");

    SemaphoreHandle_t rx_sem_handle = UartRx_InSemaphore_GetHandle();
    if (rx_sem_handle == NULL)
    {
        PrintRawBlocking("FAIL (NULL semaphore handle)\r\n");
        return false;
    }

    /* Binary semaphore must start empty (taken) so UartRx_Task blocks initially */
    if (xSemaphoreTake(rx_sem_handle, 0U) != pdFALSE)
    {
        PrintRawBlocking("FAIL (Semaphore started given instead of empty)\r\n");
        return false;
    }

    if (UartRx_InSemaphore_Init() != false)
    {
        PrintRawBlocking("FAIL (Second UartRx_InSemaphore_Init call was not rejected)\r\n");
        return false;
    }

    PrintRawBlocking("PASS\r\n");
    return true;
}

static bool Test_3_QueueInit(void)
{
    PrintRawBlocking("[TEST 3] UartRx_OutQueue_Init() & GetHandle() ... ");

    QueueHandle_t cmd_queue_handle = UartRx_OutQueue_GetHandle();
    if (cmd_queue_handle == NULL)
    {
        PrintRawBlocking("FAIL (NULL command queue handle)\r\n");
        return false;
    }

    if (uxQueueMessagesWaiting(cmd_queue_handle) != 0U)
    {
        PrintRawBlocking("FAIL (Command queue did not start empty)\r\n");
        return false;
    }

    if (uxQueueSpacesAvailable(cmd_queue_handle) != UART_RX_CMD_QUEUE_LEN)
    {
        char report[96];
        snprintf(report, sizeof(report),
                 "FAIL (Expected queue capacity %u, got %lu)\r\n",
                 (unsigned int)UART_RX_CMD_QUEUE_LEN,
                 (unsigned long)uxQueueSpacesAvailable(cmd_queue_handle));
        PrintRawBlocking(report);
        return false;
    }

    if (UartRx_OutQueue_Init() != false)
    {
        PrintRawBlocking("FAIL (Second UartRx_OutQueue_Init call was not rejected)\r\n");
        return false;
    }

    PrintRawBlocking("PASS\r\n");
    return true;
}

static bool Test_4_CommandsRegistration(void)
{
    static char help_all[HELP_BUF_SIZE];
    char        chunk[configCOMMAND_INT_MAX_OUTPUT_SIZE];
    size_t      total_len = 0U;
    BaseType_t  more_data;

    PrintRawBlocking("[TEST 4] CLI_Commands_Init() (stats, net, test) ... ");

    if (!s_uart_rx_init_result)
    {
        PrintRawBlocking("FAIL (UartRx_Init did not succeed)\r\n");
        return false;
    }

    if (CLI_Commands_Init() != false)
    {
        PrintRawBlocking("FAIL (Second CLI_Commands_Init call was not rejected)\r\n");
        return false;
    }

    /* Drain entire "help" output so FreeRTOS-Plus-CLI resets its internal cursor */
    help_all[0] = '\0';
    do
    {
        chunk[0] = '\0';
        more_data = FreeRTOS_CLIProcessCommand("help", chunk, sizeof(chunk));
        size_t chunk_len = strlen(chunk);
        size_t avail = (sizeof(help_all) - 1U) - total_len;
        size_t copy_len = (chunk_len < avail) ? chunk_len : avail;
        if (copy_len > 0U)
        {
            memcpy(&help_all[total_len], chunk, copy_len);
            total_len += copy_len;
            help_all[total_len] = '\0';
        }
    } while (more_data != pdFALSE);

    bool has_stats = (strstr(help_all, "stats:") != NULL);
    bool has_net   = (strstr(help_all, "net") != NULL);
    bool has_test  = (strstr(help_all, "test") != NULL);

    if (!has_stats || !has_net || !has_test)
    {
        char report[128];
        snprintf(report, sizeof(report),
                 "FAIL (Registered? stats=%d net=%d test=%d)\r\n",
                 (int)has_stats,
                 (int)has_net,
                 (int)has_test);
        PrintRawBlocking(report);
        return false;
    }

    PrintRawBlocking("PASS\r\n");
    return true;
}

static bool Test_5_StartDmaConfig(void)
{
    PrintRawBlocking("[TEST 5] UartRx_StartDma() circular DMA & 32B align ... ");

    if (huart3.hdmarx == NULL)
    {
        PrintRawBlocking("FAIL (huart3.hdmarx is NULL)\r\n");
        return false;
    }

    if (huart3.hdmarx->Init.Mode != DMA_CIRCULAR)
    {
        PrintRawBlocking("FAIL (RX DMA is not DMA_CIRCULAR)\r\n");
        return false;
    }

    if (huart3.RxState != HAL_UART_STATE_BUSY_RX)
    {
        PrintRawBlocking("FAIL (USART3 RxState is not HAL_UART_STATE_BUSY_RX)\r\n");
        return false;
    }

    uint32_t m0ar = huart3.hdmarx->Instance->M0AR;
    if ((m0ar == 0U) || ((m0ar & 0x1FU) != 0U))
    {
        char report[128];
        snprintf(report, sizeof(report),
                 "FAIL (Invalid/unaligned DMA M0AR=0x%08lX)\r\n",
                 (unsigned long)m0ar);
        PrintRawBlocking(report);
        return false;
    }

    /* Abort first because HAL_UARTEx_ReceiveToIdle_DMA requires HAL_UART_STATE_READY */
    (void)HAL_UART_AbortReceive(&huart3);
    bool restart_ok = UartRx_StartDma();
    uint32_t ndtr   = __HAL_DMA_GET_COUNTER(huart3.hdmarx);

    if (!restart_ok || (huart3.RxState != HAL_UART_STATE_BUSY_RX) || (ndtr == 0U) || (ndtr > UART_RX_DMA_BUFF_SIZE))
    {
        char report[128];
        snprintf(report, sizeof(report),
                 "FAIL (restart_ok=%d RxState=%d NDTR=%lu)\r\n",
                 (int)restart_ok,
                 (int)huart3.RxState,
                 (unsigned long)ndtr);
        PrintRawBlocking(report);
        return false;
    }

    PrintRawBlocking("PASS\r\n");
    return true;
}

static bool Test_6_TasksCreatedAndBlocked(void)
{
    PrintRawBlocking("[TEST 6] UartRxTask & CliCmdTask blocked + priorities ... ");

    TaskHandle_t rx_task  = xTaskGetHandle(UART_RX_TASK_NAME);
    TaskHandle_t cmd_task = xTaskGetHandle(UART_RX_CMD_TASK_NAME);

    if ((rx_task == NULL) || (cmd_task == NULL))
    {
        char report[128];
        snprintf(report, sizeof(report),
                 "FAIL (handles: rx_task=%d cmd_task=%d)\r\n",
                 (rx_task != NULL) ? 1 : 0,
                 (cmd_task != NULL) ? 1 : 0);
        PrintRawBlocking(report);
        return false;
    }

    /* Give both tasks a chance to block on their semaphore / queue */
    vTaskDelay(pdMS_TO_TICKS(10U));

    eTaskState rx_state  = eTaskGetState(rx_task);
    eTaskState cmd_state = eTaskGetState(cmd_task);
    UBaseType_t rx_prio  = uxTaskPriorityGet(rx_task);
    UBaseType_t cmd_prio = uxTaskPriorityGet(cmd_task);

    if ((rx_state != eBlocked) || (cmd_state != eBlocked))
    {
        char report[128];
        snprintf(report, sizeof(report),
                 "FAIL (Expected eBlocked: rx_state=%d cmd_state=%d)\r\n",
                 (int)rx_state,
                 (int)cmd_state);
        PrintRawBlocking(report);
        return false;
    }

    /* UartRxTask must outrank CliCmdTask so DMA draining never stalls */
    if (rx_prio <= cmd_prio)
    {
        char report[128];
        snprintf(report, sizeof(report),
                 "FAIL (Expected rx_prio > cmd_prio, got %lu <= %lu)\r\n",
                 (unsigned long)rx_prio,
                 (unsigned long)cmd_prio);
        PrintRawBlocking(report);
        return false;
    }

    if (UartRx_Task_Init() != false)
    {
        PrintRawBlocking("FAIL (Second UartRx_Task_Init call was not rejected)\r\n");
        return false;
    }

    PrintRawBlocking("PASS\r\n");
    return true;
}

static bool Test_7_RxEventCallback(void)
{
    PrintRawBlocking("[TEST 7] HAL_UARTEx_RxEventCallback() filtering & give ... ");

    SemaphoreHandle_t rx_sem_handle = UartRx_InSemaphore_GetHandle();
    TaskHandle_t      rx_task = xTaskGetHandle(UART_RX_TASK_NAME);

    if (rx_sem_handle == NULL)
    {
        PrintRawBlocking("FAIL (NULL semaphore handle)\r\n");
        return false;
    }

    if (rx_task != NULL)
    {
        vTaskSuspend(rx_task);
    }

    /* Drain any leftover token */
    while (xSemaphoreTake(rx_sem_handle, 0U) == pdTRUE)
    {
    }

    /* 1. NULL handle must be ignored */
    HAL_UARTEx_RxEventCallback(NULL, 10U);
    bool null_ignored = (uxSemaphoreGetCount(rx_sem_handle) == 0U);

    /* 2. Different USART instance must be ignored */
    UART_HandleTypeDef fake_huart;
    memset(&fake_huart, 0, sizeof(fake_huart));
    fake_huart.Instance = USART1;
    HAL_UARTEx_RxEventCallback(&fake_huart, 10U);
    bool other_ignored = (uxSemaphoreGetCount(rx_sem_handle) == 0U);

    /* 3. USART3 must release the RX binary semaphore */
    HAL_UARTEx_RxEventCallback(&huart3, 10U);
    bool usart3_gave = (xSemaphoreTake(rx_sem_handle, 0U) == pdTRUE);

    if (rx_task != NULL)
    {
        vTaskResume(rx_task);
    }

    if (!null_ignored || !other_ignored || !usart3_gave)
    {
        char report[128];
        snprintf(report, sizeof(report),
                 "FAIL (null_ign=%d other_ign=%d usart3_gave=%d)\r\n",
                 (int)null_ignored,
                 (int)other_ignored,
                 (int)usart3_gave);
        PrintRawBlocking(report);
        return false;
    }

    PrintRawBlocking("PASS\r\n");
    return true;
}

static bool Test_8_ErrorCallbackRecovery(void)
{
    PrintRawBlocking("[TEST 8] HAL_UART_ErrorCallback() DMA recovery ... ");

    if (huart3.hdmarx == NULL)
    {
        PrintRawBlocking("FAIL (huart3.hdmarx is NULL)\r\n");
        return false;
    }

    /* Abort RX to mimic HAL error abort sequence before invoking callback */
    (void)HAL_UART_AbortReceive(&huart3);
    huart3.hdmarx->Instance->M0AR = 0U;

    /* 1. NULL and non-USART3 handles must be ignored */
    HAL_UART_ErrorCallback(NULL);
    UART_HandleTypeDef fake_huart;
    memset(&fake_huart, 0, sizeof(fake_huart));
    fake_huart.Instance = USART1;
    HAL_UART_ErrorCallback(&fake_huart);

    bool ignored_ok = (huart3.hdmarx->Instance->M0AR == 0U) &&
                      (huart3.RxState == HAL_UART_STATE_READY);

    /* 2. USART3 error must re-arm Circular DMA RX */
    HAL_UART_ErrorCallback(&huart3);
    uint32_t m0ar = huart3.hdmarx->Instance->M0AR;
    bool recovered = (huart3.RxState == HAL_UART_STATE_BUSY_RX) &&
                     (m0ar != 0U) &&
                     ((m0ar & 0x1FU) == 0U);

    if (!ignored_ok || !recovered)
    {
        char report[128];
        snprintf(report, sizeof(report),
                 "FAIL (ignored_ok=%d recovered=%d RxState=%d M0AR=0x%08lX)\r\n",
                 (int)ignored_ok,
                 (int)recovered,
                 (int)huart3.RxState,
                 (unsigned long)m0ar);
        PrintRawBlocking(report);
        return false;
    }

    PrintRawBlocking("PASS\r\n");
    return true;
}

static bool Test_9_ProcessCharAndLineEditing(void)
{
    PrintRawBlocking("[TEST 9] UartRx_ProcessChar() (no echo, BS/DEL, filter) ... ");

    QueueHandle_t cmd_queue_handle = UartRx_OutQueue_GetHandle();
    TaskHandle_t  cmd_task         = xTaskGetHandle(UART_RX_CMD_TASK_NAME);

    if ((cmd_queue_handle == NULL) || (cmd_task == NULL))
    {
        PrintRawBlocking("FAIL (cmd_queue_handle or CliCmdTask unavailable)\r\n");
        return false;
    }

    /* Invalid arguments and non-printable byte must not crash or produce output */
    if (!CaptureTxBegin())
    {
        PrintRawBlocking("FAIL (TX queue/task handle unavailable)\r\n");
        return false;
    }
    UartRx_ProcessData(NULL, 5U, xTaskGetTickCount());
    UartRx_ProcessData((const uint8_t *)"abc", 0U, xTaskGetTickCount());
    UartRx_ProcessChar(0x01U, xTaskGetTickCount());
    bool invalid_ok = (CaptureTxEnd() == 0U);

    /* BS + DEL + extra BS underflow guard must produce zero echo and valid queued line */
    bool no_echo_ok = false;
    bool edit_ok    = false;

    vTaskSuspend(cmd_task);
    if (CaptureTxBegin())
    {
        TickType_t deadline = xTaskGetTickCount();
        UartRx_ProcessChar((uint8_t)'\b', deadline); /* Underflow guard on empty buffer */
        UartRx_ProcessChar((uint8_t)'s', deadline);
        UartRx_ProcessChar((uint8_t)'X', deadline);
        UartRx_ProcessChar((uint8_t)'\b', deadline); /* Erase 'X' */
        UartRx_ProcessChar((uint8_t)'t', deadline);
        UartRx_ProcessChar((uint8_t)'Y', deadline);
        UartRx_ProcessChar(0x7FU, deadline);         /* DEL 'Y' */
        UartRx_ProcessChar(0x01U, deadline);         /* Filtered non-printable byte */
        UartRx_ProcessChar((uint8_t)'a', deadline);
        UartRx_ProcessChar((uint8_t)'t', deadline);
        UartRx_ProcessChar((uint8_t)'s', deadline);
        UartRx_ProcessChar((uint8_t)'\r', deadline); /* Ignored */
        UartRx_ProcessChar((uint8_t)'\n', deadline); /* Submits "stats" */
        no_echo_ok = (CaptureTxEnd() == 0U);
    }

    static UartRx_QueueMsg_t queued_msg;
    memset(&queued_msg, 0, sizeof(queued_msg));
    if (xQueueReceive(cmd_queue_handle, &queued_msg, 0U) == pdTRUE)
    {
        edit_ok = (queued_msg.cmd == UART_RX_CMD_COMMAND) &&
                  (queued_msg.len == 5U) &&
                  (strcmp(queued_msg.data, "stats") == 0);
    }
    vTaskResume(cmd_task);

    if (!invalid_ok || !no_echo_ok || !edit_ok)
    {
        char report[128];
        snprintf(report, sizeof(report),
                 "FAIL (invalid_ok=%d no_echo_ok=%d edit_ok=%d)\r\n",
                 (int)invalid_ok,
                 (int)no_echo_ok,
                 (int)edit_ok);
        PrintRawBlocking(report);
        return false;
    }

    PrintRawBlocking("PASS\r\n");
    return true;
}

static bool Test_10_ProcessDataCliCommands(void)
{
    PrintRawBlocking("[TEST 10] Async CLI via cmd_queue & CliCmdTask ('\\r\\n' & '\\n') ...\r\n");

    bool ok_stats   = CheckCliCommand("stats\r\n",          "Stats Command has received", "stats");
    bool ok_net     = CheckCliCommand("net ip 1.2.3.4\r\n", "Net Command has received",   "net");
    bool ok_test    = CheckCliCommand("test uart\r\n",      "Test Command has received",  "test");
    bool ok_unknown = CheckCliCommand("badcmd\r\n",         "not recognised",             "unknown");
    bool ok_help    = CheckCliCommand("help\n",             "stats:",                     "help-LF");

    if (!ok_stats || !ok_net || !ok_test || !ok_unknown || !ok_help)
    {
        PrintRawBlocking("[TEST 10] FAIL\r\n");
        return false;
    }

    PrintRawBlocking("[TEST 10] PASS\r\n");
    return true;
}

static bool Test_11_MaxLenClampAndQueueFull(void)
{
    static char long_payload[UART_RX_MAX_CMD_LEN + 4U];
    static UartRx_QueueMsg_t queued_msg;
    const size_t prefix_len = 5U; /* "test " */

    PrintRawBlocking("[TEST 11] Max message len clamp & non-blocking queue full ... ");

    QueueHandle_t cmd_queue_handle = UartRx_OutQueue_GetHandle();
    TaskHandle_t  cmd_task  = xTaskGetHandle(UART_RX_CMD_TASK_NAME);

    if ((cmd_queue_handle == NULL) || (cmd_task == NULL))
    {
        PrintRawBlocking("FAIL (cmd_queue or CliCmdTask unavailable)\r\n");
        return false;
    }

    /* 11a: Max length clamp (UART_RX_MAX_CMD_LEN - 1 chars + 3 dropped 'Z's), inspect queued message */
    memcpy(long_payload, "test ", prefix_len);
    size_t fill_len = (UART_RX_MAX_CMD_LEN - 1U) - prefix_len;
    memset(&long_payload[prefix_len], 'A', fill_len);
    memcpy(&long_payload[prefix_len + fill_len], "ZZZ", 3U);
    size_t total_len = prefix_len + fill_len + 3U;

    /* Feed 3 extra 'Z' bytes beyond UART_RX_MAX_CMD_LEN - 1 and verify counter */
    uint32_t chars_before = UartRx_GetDroppedCharCount();
    UartRx_ProcessData((const uint8_t *)long_payload, (uint16_t)total_len, xTaskGetTickCount());
    uint32_t chars_after  = UartRx_GetDroppedCharCount();
    (void)WaitForUartTxIdle(1000U);

    vTaskSuspend(cmd_task);
    memset(&queued_msg, 0, sizeof(queued_msg));
    FeedBytes("\r\n");

    bool clamp_ok = false;
    if (xQueueReceive(cmd_queue_handle, &queued_msg, 0U) == pdTRUE)
    {
        clamp_ok = (queued_msg.cmd == UART_RX_CMD_COMMAND) &&
                   (queued_msg.len == (UART_RX_MAX_CMD_LEN - 1U)) &&
                   (queued_msg.data[queued_msg.len] == '\0') &&
                   (strncmp(queued_msg.data, "test AAAA", 9U) == 0) &&
                   (strchr(queued_msg.data, 'Z') == NULL) &&
                   (chars_after == (chars_before + 3U));
    }

    /* 11b: Full command queue must NOT block UartRx_ProcessData() */
    static UartRx_QueueMsg_t dummy_msg;
    memset(&dummy_msg, 0, sizeof(dummy_msg));
    dummy_msg.cmd = UART_RX_CMD_COMMAND;
    strcpy(dummy_msg.data, "stats");
    dummy_msg.len = 5U;

    for (UBaseType_t i = 0U; i < UART_RX_CMD_QUEUE_LEN; i++)
    {
        (void)xQueueSend(cmd_queue_handle, &dummy_msg, 0U);
    }

    bool full_ok = false;
    uint32_t drops_before = UartRx_GetDroppedCmdCount();
    FeedBytes("net\r\n");
    uint32_t drops_after = UartRx_GetDroppedCmdCount();
    full_ok = (uxQueueMessagesWaiting(cmd_queue_handle) == UART_RX_CMD_QUEUE_LEN) &&
              (drops_after == (drops_before + 1U));

    /* Drain dummy entries before resuming CliCmdTask */
    while (xQueueReceive(cmd_queue_handle, &dummy_msg, 0U) == pdTRUE)
    {
    }
    vTaskResume(cmd_task);

    if (!clamp_ok || !full_ok)
    {
        char report[128];
        snprintf(report, sizeof(report),
                 "FAIL (clamp_ok=%d full_ok=%d)\r\n",
                 (int)clamp_ok,
                 (int)full_ok);
        PrintRawBlocking(report);
        return false;
    }

    PrintRawBlocking("PASS\r\n");
    return true;
}

static bool Test_12_DmaBufferLinearAndWrap(void)
{
    PrintRawBlocking("[TEST 12] UartRx_Task DMA linear, idle & wrap ... ");

    SemaphoreHandle_t rx_sem_handle = UartRx_InSemaphore_GetHandle();
    if ((huart3.hdmarx == NULL) || (rx_sem_handle == NULL))
    {
        PrintRawBlocking("FAIL (hdmarx or rx_sem is NULL)\r\n");
        return false;
    }

    if (((uintptr_t)uart_rx_dma_buff & 0x1FU) != 0U)
    {
        PrintRawBlocking("FAIL (uart_rx_dma_buff is not 32-byte aligned)\r\n");
        return false;
    }

    /* Reset old_pos = 0 via UartRx_StartDma(), then abort so NDTR is writable */
    (void)HAL_UART_AbortReceive(&huart3);
    bool start_ok = UartRx_StartDma();
    (void)HAL_UART_AbortReceive(&huart3);

    /* 12a: Linear slice at offset 0..7 ("stats\r\n") */
    bool linear_ok = false;
    if (start_ok)
    {
        static const char lin_cmd[] = "stats\r\n";
        const uint16_t lin_len = (uint16_t)(sizeof(lin_cmd) - 1U);

        memset(uart_rx_dma_buff, 0U, UART_RX_DMA_BUFF_SIZE);
        memcpy(uart_rx_dma_buff, lin_cmd, lin_len);
        SCB_CleanDCache_by_Addr((uint32_t *)uart_rx_dma_buff, (int32_t)UART_RX_DMA_BUFF_SIZE);
        huart3.hdmarx->Instance->NDTR = (uint32_t)(UART_RX_DMA_BUFF_SIZE - lin_len);

        if (CaptureTxBegin())
        {
            (void)xSemaphoreGive(rx_sem_handle);
            WaitForCmdQueueDrain(100U);
            (void)CaptureTxEnd();
            linear_ok = (strstr(s_capture_buf, "Stats Command has received") != NULL) &&
                        (strstr(s_capture_buf, TEST_CLI_PROMPT) != NULL);
        }
    }

    /* 12b: Waking again with unchanged NDTR must produce zero output */
    bool idle_noop_ok = false;
    if (start_ok && CaptureTxBegin())
    {
        (void)xSemaphoreGive(rx_sem_handle);
        vTaskDelay(pdMS_TO_TICKS(CMD_TASK_SETTLE_MS));
        idle_noop_ok = (CaptureTxEnd() == 0U);
    }

    /* 12c: Circular wrap-around ("net" at 509..511 + " 1\r\n" at 0..3) */
    bool wrap_ok = false;
    if (start_ok)
    {
        (void)UartRx_StartDma();
        (void)HAL_UART_AbortReceive(&huart3);

        /* Advance old_pos to UART_RX_DMA_BUFF_SIZE - 3 via ignored 0x01 bytes */
        memset(uart_rx_dma_buff, 0x01U, UART_RX_DMA_BUFF_SIZE - 3U);
        SCB_CleanDCache_by_Addr((uint32_t *)uart_rx_dma_buff, (int32_t)UART_RX_DMA_BUFF_SIZE);
        huart3.hdmarx->Instance->NDTR = 3U;
        (void)xSemaphoreGive(rx_sem_handle);
        vTaskDelay(pdMS_TO_TICKS(10U));
        (void)WaitForUartTxIdle(500U);

        /* Write wrapped command across buffer end -> start and flush to SRAM1 */
        memcpy(&uart_rx_dma_buff[UART_RX_DMA_BUFF_SIZE - 3U], "net", 3U);
        memcpy(&uart_rx_dma_buff[0], " 1\r\n", 4U);
        SCB_CleanDCache_by_Addr((uint32_t *)uart_rx_dma_buff, (int32_t)UART_RX_DMA_BUFF_SIZE);
        huart3.hdmarx->Instance->NDTR = (uint32_t)(UART_RX_DMA_BUFF_SIZE - 4U);

        if (CaptureTxBegin())
        {
            (void)xSemaphoreGive(rx_sem_handle);
            WaitForCmdQueueDrain(100U);
            (void)CaptureTxEnd();
            wrap_ok = (strstr(s_capture_buf, "Net Command has received") != NULL) &&
                      (strstr(s_capture_buf, TEST_CLI_PROMPT) != NULL);
        }
    }

    /* Restore live Circular DMA RX for interactive terminal testing */
    (void)HAL_UART_AbortReceive(&huart3);
    (void)UartRx_StartDma();

    if (!start_ok || !linear_ok || !idle_noop_ok || !wrap_ok)
    {
        char report[128];
        snprintf(report, sizeof(report),
                 "FAIL (start=%d linear=%d noop=%d wrap=%d)\r\n",
                 (int)start_ok,
                 (int)linear_ok,
                 (int)idle_noop_ok,
                 (int)wrap_ok);
        PrintRawBlocking(report);
        return false;
    }

    PrintRawBlocking("PASS\r\n");
    return true;
}

static bool Test_13_QueueWaitBudgetBurst(void)
{
    PrintRawBlocking("[TEST 13] Shared queue-wait budget on multi-'\\n' burst ... ");

    QueueHandle_t cmd_queue_handle = UartRx_OutQueue_GetHandle();
    TaskHandle_t  cmd_task  = xTaskGetHandle(UART_RX_CMD_TASK_NAME);

    if ((cmd_queue_handle == NULL) || (cmd_task == NULL) || (huart3.Init.BaudRate == 0U))
    {
        PrintRawBlocking("FAIL (cmd_queue, cmd_task, or BaudRate invalid)\r\n");
        return false;
    }

    uint32_t   budget_ms    = UART_RX_QUEUE_WAIT_MS(huart3.Init.BaudRate);
    TickType_t budget_ticks = pdMS_TO_TICKS(budget_ms);

    /* Fill command queue while CliCmdTask is suspended */
    vTaskSuspend(cmd_task);

    static UartRx_QueueMsg_t dummy_msg;
    memset(&dummy_msg, 0, sizeof(dummy_msg));
    dummy_msg.cmd = UART_RX_CMD_COMMAND;
    strcpy(dummy_msg.data, "stats");
    dummy_msg.len = 5U;

    for (UBaseType_t i = 0U; i < UART_RX_CMD_QUEUE_LEN; i++)
    {
        (void)xQueueSend(cmd_queue_handle, &dummy_msg, 0U);
    }

    static const char burst_cmds[] = "a\nb\nc\n";
    TickType_t elapsed_ticks = 0U;
    uint32_t   drops_before  = UartRx_GetDroppedCmdCount();
    TickType_t start_tick    = xTaskGetTickCount();
    TickType_t deadline_tick = start_tick + budget_ticks;

    UartRx_ProcessData((const uint8_t *)burst_cmds,
                       (uint16_t)(sizeof(burst_cmds) - 1U),
                       deadline_tick);

    elapsed_ticks = xTaskGetTickCount() - start_tick;
    uint32_t drops_delta   = UartRx_GetDroppedCmdCount() - drops_before;
    bool     drop_cnt_ok   = (drops_delta == 3U);
    bool     queue_kept_ok = (uxQueueMessagesWaiting(cmd_queue_handle) == UART_RX_CMD_QUEUE_LEN);

    /* Drain dummy entries before resuming CliCmdTask */
    while (xQueueReceive(cmd_queue_handle, &dummy_msg, 0U) == pdTRUE)
    {
    }
    vTaskResume(cmd_task);

    /* Three '\n' commands must wait ~one budget (not 0 and not 3 * budget_ticks) */
    bool time_ok = (budget_ticks > 1U)
                   ? ((elapsed_ticks >= (budget_ticks - 1U)) && (elapsed_ticks <= (budget_ticks + 2U)))
                   : (elapsed_ticks <= (budget_ticks + 2U));

    if (!time_ok || !drop_cnt_ok || !queue_kept_ok)
    {
        char report[160];
        snprintf(report, sizeof(report),
                 "FAIL (elapsed=%lu ticks, budget=%lu, drops=%lu, queue_ok=%d)\r\n",
                 (unsigned long)elapsed_ticks,
                 (unsigned long)budget_ticks,
                 (unsigned long)drops_delta,
                 (int)queue_kept_ok);
        PrintRawBlocking(report);
        return false;
    }

    PrintRawBlocking("PASS\r\n");
    return true;
}

static void UartRx_TestRunnerTask(void *argument)
{
    (void)argument;
    char summary[320];
    uint32_t passed = 0U;
    const uint32_t total = 13U;

    vTaskDelay(pdMS_TO_TICKS(50U));

    PrintRawBlocking("\r\n====================================================\r\n");
    PrintRawBlocking("        UartRx TDD Test Suite (921600 baud)         \r\n");
    PrintRawBlocking("====================================================\r\n");

    if (Test_1_Init())                         { passed++; }
    if (Test_2_SemaphoreInit())                { passed++; }
    if (Test_3_QueueInit())                    { passed++; }
    if (Test_4_CommandsRegistration())         { passed++; }
    if (Test_5_StartDmaConfig())               { passed++; }
    if (Test_6_TasksCreatedAndBlocked())       { passed++; }
    if (Test_7_RxEventCallback())              { passed++; }
    if (Test_8_ErrorCallbackRecovery())        { passed++; }
    if (Test_9_ProcessCharAndLineEditing())    { passed++; }
    if (Test_10_ProcessDataCliCommands())      { passed++; }
    if (Test_11_MaxLenClampAndQueueFull())     { passed++; }
    if (Test_12_DmaBufferLinearAndWrap())      { passed++; }
    if (Test_13_QueueWaitBudgetBurst())        { passed++; }

    snprintf(summary, sizeof(summary),
             "\r\n====================================================\r\n"
             "  TDD SUMMARY: %lu / %lu TESTS PASSED (%s)\r\n"
             "====================================================\r\n",
             (unsigned long)passed,
             (unsigned long)total,
             (passed == total) ? "GREEN - ALL PASS" : "RED - KEEP GOING");
    PrintRawBlocking(summary);

    if (passed == total)
    {
        PrintRawBlocking("Interactive CLI live! Try: help | stats | net ip 1.2.3.4 | test uart\r\n> ");
    }

    /* Visual LED feedback on Nucleo-F756ZG:
     * LD1 (Green) blinks if all tests pass; LD3 (Red) blinks if any test fails. */
    GPIO_TypeDef *led_port = (passed == total) ? LD1_GPIO_Port : LD3_GPIO_Port;
    uint16_t led_pin       = (passed == total) ? LD1_Pin       : LD3_Pin;

    for (;;)
    {
        HAL_GPIO_TogglePin(led_port, led_pin);
        vTaskDelay(pdMS_TO_TICKS(500U));
    }
}
