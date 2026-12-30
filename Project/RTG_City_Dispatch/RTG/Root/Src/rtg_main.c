/**
 ******************************************************************************
 * @file           : rtg_main.c
 * @brief          : Application initialization, driver setup, and FreeRTOS
 *                   scheduler entry point.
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
#if (RTG_RUN_UART_RX_TESTS == 1)
#include "uart_rx_tests.h"
#endif

/* Private defines -----------------------------------------------------------*/
#if (USE_SEGGER_SW == 1)
#define SYSVIEW_WAIT_TIMEOUT_MS    (5000U)
#endif

#if (RTG_RUN_UART_RX_TESTS == 0)
/* 512 words (2048 bytes) provides stack headroom for demo tasks */
#define DEMO_TASK_STACK_WORDS      (512U)
#endif

/* Private macros ------------------------------------------------------------*/

/* Private typedef -----------------------------------------------------------*/

/* Private constants ---------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

/* Exported variables --------------------------------------------------------*/

/** @brief Indicates whether drivers and SystemView are ready for RTOS logging */
volatile bool system_init = false;

/* Private function prototypes -----------------------------------------------*/
#if (RTG_RUN_UART_RX_TESTS == 0)
static void Task1(void *argument);
static void Task2(void *argument);
#endif

/* Private functions ---------------------------------------------------------*/
#if (RTG_RUN_UART_RX_TESTS == 0)
/**
 * @brief  Demo task 1: turns on blue LED (LD2) and toggles green LED (LD1).
 * @param  argument: Unused task parameter.
 */
static void Task1(void *argument)
{
    (void)argument;
    uint32_t iteration_count = 0U;

    /* Turn on blue LED to indicate FreeRTOS scheduler has started */
    HAL_GPIO_WritePin(LD2_GPIO_Port, LD2_Pin, GPIO_PIN_SET);

#if (USE_SEGGER_SW == 1)
    /* Spin until SystemView host app enters Record mode */
    while (SEGGER_SYSVIEW_IsStarted() == 0U)
    {
    }
#endif

    RTG_PRINTF("Task1: loop starting...\r\n");

    for (;;)
    {
        HAL_GPIO_TogglePin(LD1_GPIO_Port, LD1_Pin);
        iteration_count++;

        RTG_PRINTF("Task1: LED toggled. Iteration: %u\r\n", (unsigned int)iteration_count);
        vTaskDelay(pdMS_TO_TICKS(500U));
    }
}

/**
 * @brief  Demo task 2: toggles red LED (LD3) periodically.
 * @param  argument: Unused task parameter.
 */
static void Task2(void *argument)
{
    (void)argument;
    uint32_t iteration_count = 0U;

    for (;;)
    {
        HAL_GPIO_TogglePin(LD3_GPIO_Port, LD3_Pin);
        iteration_count++;

        RTG_PRINTF("Task2: LED toggled. Iteration: %u\r\n", (unsigned int)iteration_count);
        vTaskDelay(pdMS_TO_TICKS(500U));
    }
}
#endif

/* Exported functions --------------------------------------------------------*/

/**
 * @brief  Initializes application drivers, configures SystemView (if enabled),
 *         creates tasks (or TDD test runner), and launches FreeRTOS scheduler.
 */
void rtg_main(void)
{
    /* Before system_init is true, RTG_PRINTF uses blocking stdio printf() */
    RTG_PRINTF("Starting Application\r\n");

    /* 1. Initialize application drivers */
    bool uart_tx_ok = UartTx_Init();

#if (USE_SEGGER_SW == 1)
    /* 2. Configure SEGGER SystemView tracing before starting the scheduler */
    SEGGER_SYSVIEW_Conf();
#endif

    /* Mark drivers and tracing ready so tasks route RTG_PRINTF via UartTx DMA */
    system_init = uart_tx_ok;

    bool uart_rx_ok = UartRx_Init();
    bool rtg_init_state = uart_tx_ok && uart_rx_ok;

    /* 3. Create tasks and start the FreeRTOS scheduler */
#if (RTG_RUN_UART_RX_TESTS == 1)
    (void)rtg_init_state;
    if (UartRxTests_Setup(uart_rx_ok))
    {
        vTaskStartScheduler();
    }
#else
    if (rtg_init_state)
    {
        if (xTaskCreate(Task1, "task1", DEMO_TASK_STACK_WORDS, NULL, tskIDLE_PRIORITY + 3U, NULL) == pdPASS)
        {
            if (xTaskCreate(Task2, "task2", DEMO_TASK_STACK_WORDS, NULL, tskIDLE_PRIORITY + 2U, NULL) == pdPASS)
            {
                vTaskStartScheduler();
            }
        }
    }
#endif

    /* Only reached if there was not enough heap for the idle/timer tasks */
    system_init = false;
    RTG_PRINTF("Scheduler failed to start\r\n");
    for (;;)
    {
    }
}
