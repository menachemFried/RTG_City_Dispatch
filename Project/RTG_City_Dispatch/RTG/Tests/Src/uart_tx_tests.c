/**
 ******************************************************************************
 * @file           : uart_tx_tests.c
 * @brief          : On-target TDD test suite for UartTx (Queue + LwRB + DMA).
 *
 * Test Progression (TDD):
 *   1. Test_Init                     - Verifies UartTx_Init() succeeds.
 *   2. Test_InvalidArguments         - Verifies NULL, len=0, and len>MAX checks.
 *   3. Test_SingleMessageDma         - Verifies 1 message actually goes out via DMA.
 *   4. Test_SequentialCounter        - Sends 100 ordered counter lines (001..100)
 *                                      forcing LwRB wrap-around & Queue backpressure.
 *   5. Test_MaxSizeFloodNoLoss       - Floods 50 max-size (256B) messages back-to-back
 *                                      verifying zero loss & boundary len == MAX.
 *   6. Test_MultiTaskConcurrentFlood - 3 tasks flooding concurrently at once.
 *   7. Test_RingBuffFullKeepsInQueue - Proves that when LwRB fills up, excess
 *                                      messages stay safely in the Queue until
 *                                      DMA frees space in LwRB.
 *   8. Test_RtgPrintfViaUartTxDma    - Verifies RTG_PRINTF() routes formatted
 *                                      output through UartTx Normal DMA.
 *   9. Test_SendBinaryWithNullBytes  - Verifies UartTx_Send() transmits raw
 *                                      binary frames containing 0x00 bytes
 *                                      without C-string truncation.
 ******************************************************************************
 */

/* Includes ------------------------------------------------------------------*/
#include "uart_tx_tests.h"
#include <stdio.h>
#include <string.h>
#include "main.h"
#include "usart.h"
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include "semphr.h"
#include "lwrb.h"
#include "rtg_main.h"
#include "uart_tx.h"
#include "uart_tx_queues.h"

/* Private defines -----------------------------------------------------------*/
#define TEST_RUNNER_STACK_WORDS        (512U)
#define TEST_RUNNER_PRIORITY           (tskIDLE_PRIORITY + 2U)

#define COUNTER_TEST_TOTAL_MSGS        (100U)

#define FLOOD_PRODUCER_COUNT           (3U)
#define FLOOD_MSGS_PER_PRODUCER        (25U)
#define FLOOD_PRODUCER_STACK_WORDS     (256U)

/* Private typedef -----------------------------------------------------------*/
typedef struct
{
    char              tag;
    volatile uint32_t sent_ok;
    volatile bool     done;
} FloodProducerCtx_t;

/* Private variables ---------------------------------------------------------*/
static bool s_uart_tx_init_result = false;
static volatile bool s_flood_start_gate = false;
static FloodProducerCtx_t s_producers[FLOOD_PRODUCER_COUNT];

/* Private function prototypes -----------------------------------------------*/
static void UartTx_TestRunnerTask(void *argument);
static bool WaitForUartTxIdle(uint32_t timeout_ms);
static void PrintRawBlocking(const char *str);

static bool Test_1_Init(void);
static bool Test_2_InvalidArguments(void);
static bool Test_3_SingleMessageDma(void);
static bool Test_4_SequentialCounter(void);
static bool Test_5_MaxSizeFloodNoLoss(void);
static bool Test_6_MultiTaskConcurrentFlood(void);
static bool Test_7_RingBuffFullKeepsInQueue(void);
static bool Test_8_RtgPrintfViaUartTxDma(void);
static bool Test_9_SendBinaryWithNullBytes(void);
static void FloodProducerTask(void *argument);

/* Exported functions --------------------------------------------------------*/
bool UartTxTests_Setup(bool uart_tx_init_ok)
{
    /* Record the result of UartTx_Init() executed in rtg_main() */
    s_uart_tx_init_result = uart_tx_init_ok;

    BaseType_t rc = xTaskCreate(
        UartTx_TestRunnerTask,
        "UartTxTest",
        TEST_RUNNER_STACK_WORDS,
        NULL,
        TEST_RUNNER_PRIORITY,
        NULL);

    return (rc == pdPASS);
}

/* Private functions ---------------------------------------------------------*/

/**
 * @brief Direct blocking UART print used ONLY by the test harness when DMA is idle,
 *        so test status output is visible even before UartTx is implemented.
 */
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

/**
 * @brief Waits until USART3 TX DMA and HAL state remain READY continuously for 15 ms
 *        (ensuring both Queue and LwRB wrap-around blocks have finished draining).
 */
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

static bool Test_1_Init(void)
{
    PrintRawBlocking("\r\n[TEST 1] UartTx_Init() ... ");
    if (!s_uart_tx_init_result)
    {
        PrintRawBlocking("FAIL (returned false)\r\n");
        return false;
    }

    PrintRawBlocking("PASS\r\n");
    return true;
}

static bool Test_2_InvalidArguments(void)
{
    static char oversized[UART_TX_MAX_MSG_LEN + 8U];
    const char *valid_probe = "  -> [T2] Valid UartTx_Send enqueue check OK\r\n";
    memset(oversized, 'A', sizeof(oversized));

    PrintRawBlocking("[TEST 2] UartTx_Send() argument validation ...\r\n");

    bool null_rejected     = (UartTx_Send(NULL, 10U) == false);
    bool zero_len_rejected = (UartTx_Send("hello", 0U) == false);
    bool too_long_rejected = (UartTx_Send(oversized, (uint16_t)(UART_TX_MAX_MSG_LEN + 1U)) == false);
    bool valid_accepted    = UartTx_Send(valid_probe, (uint16_t)strlen(valid_probe));

    (void)WaitForUartTxIdle(300U);

    if (!null_rejected || !zero_len_rejected || !too_long_rejected)
    {
        PrintRawBlocking("[TEST 2] FAIL (Accepted invalid NULL / 0-len / oversized msg)\r\n");
        return false;
    }

    if (!valid_accepted)
    {
        PrintRawBlocking("[TEST 2] FAIL (Valid message was rejected by UartTx_Send)\r\n");
        return false;
    }

    PrintRawBlocking("[TEST 2] PASS\r\n");
    return true;
}

static bool Test_3_SingleMessageDma(void)
{
    const char *msg = "  -> [T3] Hello from UartTx Normal DMA!\r\n";
    const uint16_t len = (uint16_t)strlen(msg);

    PrintRawBlocking("[TEST 3] Single message over DMA ...\r\n");

    /* Clear DMA memory address register before test so we can prove DMA actually ran */
    if (huart3.hdmatx != NULL)
    {
        huart3.hdmatx->Instance->M0AR = 0U;
    }

    bool ok = UartTx_Send(msg, len);
    bool idle_ok = WaitForUartTxIdle(500U);
    bool dma_used = (huart3.hdmatx != NULL) && (huart3.hdmatx->Instance->M0AR != 0U);

    if (!ok)
    {
        PrintRawBlocking("[TEST 3] FAIL (UartTx_Send returned false)\r\n");
        return false;
    }
    if (!dma_used)
    {
        PrintRawBlocking("[TEST 3] FAIL (Message enqueued, but HAL_UART_Transmit_DMA never ran)\r\n");
        return false;
    }
    if (!idle_ok)
    {
        PrintRawBlocking("[TEST 3] FAIL (UART TX did not return to READY / error occurred)\r\n");
        return false;
    }

    PrintRawBlocking("[TEST 3] PASS\r\n");
    return true;
}

static bool Test_4_SequentialCounter(void)
{
    char line[80];
    uint32_t sent_count = 0U;

    PrintRawBlocking("[TEST 4] Sequential Counter (001..100) + LwRB Wrap-Around + Backpressure:\r\n");
    PrintRawBlocking("  --- BEGIN EXPECTED SEQUENCE (001 to 100) ---\r\n");

    for (uint32_t i = 1U; i <= COUNTER_TEST_TOTAL_MSGS; i++)
    {
        int n = snprintf(line, sizeof(line),
                         "  [CNT %03lu/%03lu] UartTx ordered DMA message check\r\n",
                         (unsigned long)i,
                         (unsigned long)COUNTER_TEST_TOTAL_MSGS);

        if ((n <= 0) || !UartTx_Send(line, (uint16_t)n))
        {
            break;
        }
        sent_count++;
    }

    bool idle_ok = WaitForUartTxIdle(2000U);
    PrintRawBlocking("  --- END EXPECTED SEQUENCE (001 to 100) ---\r\n");

    if (sent_count != COUNTER_TEST_TOTAL_MSGS)
    {
        snprintf(line, sizeof(line),
                 "[TEST 4] FAIL (Only %lu/%lu messages accepted)\r\n",
                 (unsigned long)sent_count,
                 (unsigned long)COUNTER_TEST_TOTAL_MSGS);
        PrintRawBlocking(line);
        return false;
    }

    if (!idle_ok)
    {
        PrintRawBlocking("[TEST 4] FAIL (DMA hung or UART error during burst)\r\n");
        return false;
    }

    PrintRawBlocking("[TEST 4] PASS (Verify visually above: 001..100 in order without gaps)\r\n");
    return true;
}

static bool Test_5_MaxSizeFloodNoLoss(void)
{
    static char max_payload[UART_TX_MAX_MSG_LEN];
    memset(max_payload, '#', sizeof(max_payload) - 2U);
    max_payload[sizeof(max_payload) - 2U] = '\r';
    max_payload[sizeof(max_payload) - 1U] = '\n';

    PrintRawBlocking("[TEST 5] Max-size (256B) saturation burst & boundary check ...\r\n");

    const uint32_t burst_count = UART_TX_QUEUE_LEN + 18U;
    uint32_t sent_ok = 0U;

    for (uint32_t i = 0U; i < burst_count; i++)
    {
        if (!UartTx_Send(max_payload, (uint16_t)UART_TX_MAX_MSG_LEN))
        {
            break;
        }
        sent_ok++;
    }

    bool idle_ok = WaitForUartTxIdle(2500U);

    if ((sent_ok != burst_count) || !idle_ok)
    {
        char report[96];
        snprintf(report, sizeof(report),
                 "[TEST 5] FAIL (Sent %lu/%lu max-size msgs, idle_ok=%d)\r\n",
                 (unsigned long)sent_ok,
                 (unsigned long)burst_count,
                 (int)idle_ok);
        PrintRawBlocking(report);
        return false;
    }

    PrintRawBlocking("[TEST 5] PASS\r\n");
    return true;
}

static void FloodProducerTask(void *argument)
{
    FloodProducerCtx_t *ctx = (FloodProducerCtx_t *)argument;
    char msg[64];

    while (!s_flood_start_gate)
    {
        vTaskDelay(pdMS_TO_TICKS(1U));
    }

    for (uint32_t i = 1U; i <= FLOOD_MSGS_PER_PRODUCER; i++)
    {
        int n = snprintf(msg, sizeof(msg),
                         "  [TASK-%c %02lu/%02lu] Concurrent flood line\r\n",
                         ctx->tag,
                         (unsigned long)i,
                         (unsigned long)FLOOD_MSGS_PER_PRODUCER);

        if ((n > 0) && UartTx_Send(msg, (uint16_t)n))
        {
            ctx->sent_ok++;
        }
    }

    ctx->done = true;
    vTaskDelete(NULL);
}

static bool Test_6_MultiTaskConcurrentFlood(void)
{
    PrintRawBlocking("[TEST 6] Multi-task concurrent flood (3 tasks x 25 msgs) ...\r\n");

    s_flood_start_gate = false;
    for (uint32_t i = 0U; i < FLOOD_PRODUCER_COUNT; i++)
    {
        s_producers[i].tag = (char)('A' + i);
        s_producers[i].sent_ok = 0U;
        s_producers[i].done = false;

        if (xTaskCreate(FloodProducerTask,
                        "TxFlood",
                        FLOOD_PRODUCER_STACK_WORDS,
                        &s_producers[i],
                        TEST_RUNNER_PRIORITY,
                        NULL) != pdPASS)
        {
            PrintRawBlocking("[TEST 6] FAIL (Could not spawn producer task)\r\n");
            return false;
        }
    }

    /* Release all 3 producer tasks simultaneously */
    s_flood_start_gate = true;

    uint32_t wait_ms = 0U;
    while (wait_ms < 3000U)
    {
        bool all_done = true;
        for (uint32_t i = 0U; i < FLOOD_PRODUCER_COUNT; i++)
        {
            if (!s_producers[i].done)
            {
                all_done = false;
                break;
            }
        }
        if (all_done)
        {
            break;
        }
        vTaskDelay(pdMS_TO_TICKS(10U));
        wait_ms += 10U;
    }

    bool idle_ok = WaitForUartTxIdle(2000U);

    uint32_t total_sent = 0U;
    for (uint32_t i = 0U; i < FLOOD_PRODUCER_COUNT; i++)
    {
        total_sent += s_producers[i].sent_ok;
    }

    const uint32_t expected_total = FLOOD_PRODUCER_COUNT * FLOOD_MSGS_PER_PRODUCER;
    if ((total_sent != expected_total) || !idle_ok)
    {
        char report[96];
        snprintf(report, sizeof(report),
                 "[TEST 6] FAIL (Sent %lu/%lu msgs, idle_ok=%d)\r\n",
                 (unsigned long)total_sent,
                 (unsigned long)expected_total,
                 (int)idle_ok);
        PrintRawBlocking(report);
        return false;
    }

    PrintRawBlocking("[TEST 6] PASS (Verify no torn/interleaved lines above)\r\n");
    return true;
}

static bool Test_7_RingBuffFullKeepsInQueue(void)
{
    /*
     * Send 26 messages x 256B = 6,656 bytes (fits in the 32-slot Queue without
     * blocking the caller, while exceeding the 4,096B LwRB capacity by >2,500B).
     * At 921,600 baud (~92B/ms), after 6 ms at most ~550B have left the wire,
     * so LwRB MUST be packed full (free <= 256B) and the excess messages MUST
     * still be waiting safely inside the FreeRTOS Queue!
     */
    const uint32_t msg_count = 26U;
    static char    msg_buf[UART_TX_MAX_MSG_LEN];
    char           report[192];

    PrintRawBlocking("[TEST 7] LwRB full -> excess messages stay in Queue ...\r\n");

    lwrb_t        *tx_lwrb  = UartTx_Lwrb_GetHandle();
    QueueHandle_t  tx_queue = UartTx_Queue_GetHandle();

    if ((tx_lwrb == NULL) || (tx_queue == NULL))
    {
        PrintRawBlocking("[TEST 7] FAIL (NULL LwRB or Queue handle)\r\n");
        return false;
    }

    for (uint32_t i = 1U; i <= msg_count; i++)
    {
        memset(msg_buf, '.', sizeof(msg_buf));
        int hdr_len = snprintf(msg_buf, sizeof(msg_buf),
                               "  [RB-FULL %02lu/%02lu] ",
                               (unsigned long)i,
                               (unsigned long)msg_count);
        if ((hdr_len > 0) && ((size_t)hdr_len < sizeof(msg_buf)))
        {
            /* Replace snprintf's NUL terminator so all 256 bytes are printable */
            msg_buf[hdr_len] = '.';
        }
        msg_buf[UART_TX_MAX_MSG_LEN - 2U] = '\r';
        msg_buf[UART_TX_MAX_MSG_LEN - 1U] = '\n';

        if (!UartTx_Send(msg_buf, (uint16_t)UART_TX_MAX_MSG_LEN))
        {
            PrintRawBlocking("[TEST 7] FAIL (UartTx_Send failed while filling queue)\r\n");
            return false;
        }
    }

    /* Yield for 6 ms so UartTx_Task fills LwRB to capacity and starts DMA */
    vTaskDelay(pdMS_TO_TICKS(6U));

    /* Sample live state while DMA is mid-transmission */
    size_t      mid_rb_full   = lwrb_get_full(tx_lwrb);
    size_t      mid_rb_free   = lwrb_get_free(tx_lwrb);
    UBaseType_t mid_q_waiting = uxQueueMessagesWaiting(tx_queue);

    /* Now wait for all remaining queued messages to drain through LwRB & DMA */
    bool        idle_ok        = WaitForUartTxIdle(2000U);
    size_t      end_rb_full    = lwrb_get_full(tx_lwrb);
    UBaseType_t end_q_waiting  = uxQueueMessagesWaiting(tx_queue);

    snprintf(report, sizeof(report),
             "  -> Mid-burst snapshot : LwRB full=%luB (free=%luB), Queue waiting=%lu msgs\r\n"
             "  -> Post-drain snapshot: LwRB full=%luB, Queue waiting=%lu msgs\r\n",
             (unsigned long)mid_rb_full,
             (unsigned long)mid_rb_free,
             (unsigned long)mid_q_waiting,
             (unsigned long)end_rb_full,
             (unsigned long)end_q_waiting);
    PrintRawBlocking(report);

    if ((mid_rb_free > UART_TX_MAX_MSG_LEN) || (mid_q_waiting == 0U))
    {
        PrintRawBlocking("[TEST 7] FAIL (Expected LwRB full AND remaining msgs held in Queue)\r\n");
        return false;
    }

    if (!idle_ok || (end_rb_full != 0U) || (end_q_waiting != 0U))
    {
        PrintRawBlocking("[TEST 7] FAIL (Queue or LwRB did not drain completely to 0)\r\n");
        return false;
    }

    PrintRawBlocking("[TEST 7] PASS\r\n");
    return true;
}

static bool Test_8_RtgPrintfViaUartTxDma(void)
{
    const uint32_t printf_lines = 15U;

    PrintRawBlocking("[TEST 8] RTG_PRINTF() formatting & DMA transmission ...\r\n");

    /* Clear DMA memory address register so we can prove RTG_PRINTF used UartTx DMA */
    if (huart3.hdmatx != NULL)
    {
        huart3.hdmatx->Instance->M0AR = 0U;
    }

    for (uint32_t i = 1U; i <= printf_lines; i++)
    {
        RTG_PRINTF("  [RTG_PRINTF %02lu/%02lu] str=%s val=%lu hex=0x%04lX\r\n",
                   (unsigned long)i,
                   (unsigned long)printf_lines,
                   "OK",
                   (unsigned long)(i * 10U),
                   (unsigned long)(0xBEE0U + i));
    }

    bool idle_ok  = WaitForUartTxIdle(1000U);
    bool dma_used = (huart3.hdmatx != NULL) && (huart3.hdmatx->Instance->M0AR != 0U);

    if (!dma_used)
    {
        PrintRawBlocking("[TEST 8] FAIL (RTG_PRINTF used blocking printf instead of UartTx DMA)\r\n");
        return false;
    }

    if (!idle_ok)
    {
        PrintRawBlocking("[TEST 8] FAIL (UART TX did not return to READY after RTG_PRINTF)\r\n");
        return false;
    }

    PrintRawBlocking("[TEST 8] PASS\r\n");
    return true;
}

static bool Test_9_SendBinaryWithNullBytes(void)
{
    /* Raw binary frame containing three embedded 0x00 bytes in the middle */
    static const uint8_t binary_frame[] = {
        ' ', ' ', '-', '>', ' ', '[', 'T', '9', ' ', 'B', 'I', 'N', ':', ' ',
        'A', 'B', 0x00U, 0x00U, 0x00U, 'C', 'D', ' ', 'O', 'K', ']', '\r', '\n'
    };
    const uint16_t frame_len = (uint16_t)sizeof(binary_frame);

    PrintRawBlocking("[TEST 9] UartTx_Send() binary frame with embedded 0x00 bytes ...\r\n");

    lwrb_t *tx_lwrb = UartTx_Lwrb_GetHandle();
    if (tx_lwrb == NULL)
    {
        PrintRawBlocking("[TEST 9] FAIL (NULL LwRB handle)\r\n");
        return false;
    }

    size_t r_before = (size_t)tx_lwrb->r_ptr;
    if (huart3.hdmatx != NULL)
    {
        huart3.hdmatx->Instance->M0AR = 0U;
    }

    bool send_ok  = UartTx_Send((const char *)binary_frame, frame_len);
    bool idle_ok  = WaitForUartTxIdle(500U);
    bool dma_used = (huart3.hdmatx != NULL) && (huart3.hdmatx->Instance->M0AR != 0U);

    if (!send_ok)
    {
        PrintRawBlocking("[TEST 9] FAIL (UartTx_Send returned false on valid binary frame)\r\n");
        return false;
    }

    size_t r_after    = (size_t)tx_lwrb->r_ptr;
    size_t bytes_sent = (r_after >= r_before)
                      ? (r_after - r_before)
                      : ((size_t)tx_lwrb->size - r_before + r_after);

    /* Prove DMA transferred all `frame_len` bytes (not truncated at first 0x00!) */
    if (!dma_used || (bytes_sent != (size_t)frame_len) || !idle_ok)
    {
        char report[120];
        snprintf(report, sizeof(report),
                 "[TEST 9] FAIL (Expected %uB over DMA including bytes after 0x00, got %luB)\r\n",
                 (unsigned int)frame_len,
                 (unsigned long)bytes_sent);
        PrintRawBlocking(report);
        return false;
    }

    PrintRawBlocking("[TEST 9] PASS\r\n");
    return true;
}

static void UartTx_TestRunnerTask(void *argument)
{
    (void)argument;
    char summary[256];
    uint32_t passed = 0U;
    const uint32_t total = 9U;

    vTaskDelay(pdMS_TO_TICKS(50U));

    PrintRawBlocking("\r\n====================================================\r\n");
    PrintRawBlocking("        UartTx TDD Test Suite (921600 baud)         \r\n");
    PrintRawBlocking("====================================================\r\n");

    if (Test_1_Init())                     { passed++; }
    if (Test_2_InvalidArguments())         { passed++; }
    if (Test_3_SingleMessageDma())         { passed++; }
    if (Test_4_SequentialCounter())        { passed++; }
    if (Test_5_MaxSizeFloodNoLoss())       { passed++; }
    if (Test_6_MultiTaskConcurrentFlood()) { passed++; }
    if (Test_7_RingBuffFullKeepsInQueue()) { passed++; }
    if (Test_8_RtgPrintfViaUartTxDma())    { passed++; }
    if (Test_9_SendBinaryWithNullBytes())  { passed++; }

    snprintf(summary, sizeof(summary),
             "\r\n====================================================\r\n"
             "  TDD SUMMARY: %lu / %lu TESTS PASSED (%s)\r\n"
             "====================================================\r\n",
             (unsigned long)passed,
             (unsigned long)total,
             (passed == total) ? "GREEN - ALL PASS" : "RED - KEEP GOING");
    PrintRawBlocking(summary);

    /* Visual LED feedback on Nucleo-F756ZG:
     * LD1 (Green) blinks if all 6 pass; LD3 (Red) blinks if any test fails. */
    GPIO_TypeDef *led_port = (passed == total) ? LD1_GPIO_Port : LD3_GPIO_Port;
    uint16_t led_pin       = (passed == total) ? LD1_Pin       : LD3_Pin;

    for (;;)
    {
        HAL_GPIO_TogglePin(led_port, led_pin);
        vTaskDelay(pdMS_TO_TICKS(500U));
    }
}
