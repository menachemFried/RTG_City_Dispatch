/**
 ******************************************************************************
 * @file           : rtg_main.c
 * @brief          : Application initialization, middleware/module setup, and
 *                   FreeRTOS scheduler entry point.
 ******************************************************************************
 */

/* Includes ------------------------------------------------------------------*/
#include "rtg_main.h"
#include <stdio.h>
#include "main.h"
#include "FreeRTOS.h"
#include "task.h"
#include "uart_tx.h"
#include "uart_rx.h"
#include "heartbeat.h"
#include "police.h"
#include "fire.h"
#include "ambulance.h"
#include "maintenance.h"
#include "dispatcher.h"
#include "udp_server.h"
#if (RTG_RUN_UART_RX_TESTS == 1)
#include "uart_rx_tests.h"
#endif

/* Private defines -----------------------------------------------------------*/
#if (USE_SEGGER_SW == 1)
#define SYSVIEW_WAIT_TIMEOUT_MS    (5000U)
#endif

/* Private macros ------------------------------------------------------------*/

/* Private typedef -----------------------------------------------------------*/

/* Private constants ---------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

/* Exported variables --------------------------------------------------------*/

/** @brief Indicates whether drivers and SystemView are ready for RTOS logging */
volatile bool system_init = false;

/* Private function prototypes -----------------------------------------------*/
static bool rtg_middlewares_init(void);
#if (RTG_RUN_UART_RX_TESTS == 0)
static bool rtg_modules_init(void);
#endif

/* Private functions ---------------------------------------------------------*/

/**
 * @brief  Initializes middleware stacks (SystemView if enabled, LwIP/ETH).
 * @retval true if middleware initialization succeeded.
 */
static bool rtg_middlewares_init(void)
{
    /* Note: MX_LWIP_Init() must run inside task context (UdpServer_Task) after
     * vTaskStartScheduler(), because xTaskCreate() masks BASEPRI before the
     * scheduler starts, which blocks TIM6 (priority 15) used by HAL_Delay()
     * inside HAL_ETH_Init() / LAN8742_Init(). */
    return true;
}

#if (RTG_RUN_UART_RX_TESTS == 0)
/**
 * @brief  Initializes application modules in strict dependency order so every
 *         queue, semaphore, and task exists before the scheduler starts.
 * @retval true if every module initialized successfully, false otherwise.
 */
static bool rtg_modules_init(void)
{
    bool ok = true;

    ok = ok && UartRx_Init();
    ok = ok && Heartbeat_Init();
    ok = ok && Police_Init();
    ok = ok && Fire_Init();
    ok = ok && Ambulance_Init();
    ok = ok && Maintenance_Init();
    ok = ok && Dispatcher_Init();
    ok = ok && UdpServer_Init();

    return ok;
}
#endif

/* Exported functions --------------------------------------------------------*/

/**
 * @brief  Initializes UartTx, middlewares, and application modules (or TDD
 *         test runner), then launches the FreeRTOS scheduler.
 */
void rtg_main(void)
{
    /* Before system_init is true, RTG_PRINTF uses blocking stdio printf() */
    RTG_PRINTF("Starting Application\r\n");

#if (USE_SEGGER_SW == 1)
    /* Configure SEGGER SystemView before creating any FreeRTOS objects */
    SEGGER_SYSVIEW_Conf();
#endif

    /* 1. Initialize async UART TX first so RTG_PRINTF can route via DMA once running */
    bool uart_tx_ok = UartTx_Init();

    /* 2. Initialize middleware stacks */
    bool middlewares_ok = rtg_middlewares_init();

    /* 3. Initialize application modules (or test suite) and start scheduler */
#if (RTG_RUN_UART_RX_TESTS == 1)
    (void)middlewares_ok;
    system_init = uart_tx_ok;
    bool uart_rx_ok = UartRx_Init();
    if (UartRxTests_Setup(uart_rx_ok))
    {
        vTaskStartScheduler();
    }
#else
    bool modules_ok = rtg_modules_init();
    if (uart_tx_ok && middlewares_ok && modules_ok)
    {
        RTG_PRINTF("FreeRTOS heap free (before LwIP): %u B (min ever: %u B)\r\n",
                   (unsigned int)xPortGetFreeHeapSize(),
                   (unsigned int)xPortGetMinimumEverFreeHeapSize());
        system_init = true;
        vTaskStartScheduler();
    }
#endif

    /* Only reached if init failed or heap was insufficient for idle/timer tasks */
    system_init = false;
    RTG_PRINTF("Scheduler failed to start\r\n");
    for (;;)
    {
    }
}
