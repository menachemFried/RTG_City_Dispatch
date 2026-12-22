/**
 ******************************************************************************
 * @file           : rtg_main.h
 * @brief          : Application entry point and global RTG logging macro.
 *                   Called from main() (USER CODE BEGIN 2) after CubeMX has
 *                   initialized clocks and peripherals.
 ******************************************************************************
 */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef RTG_MAIN_H_
#define RTG_MAIN_H_

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include "FreeRTOS.h"
#include "uart_tx.h"
#if (USE_SEGGER_SW == 1)
#include "SEGGER_SYSVIEW.h"
#endif

/* Exported defines ----------------------------------------------------------*/

/* Set to 1 to boot directly into the UartTx TDD test runner, 0 for normal app */
#define RTG_RUN_UART_TX_TESTS      (1)

/* Exported macros -----------------------------------------------------------*/

/**
 * @brief  Unified RTG formatted output macro.
 *         - Before system initialization (`system_init == false`): falls back
 *           to blocking stdio printf() so early boot / error messages print.
 *         - After system initialization (`system_init == true`): transmits
 *           asynchronously via UartTx_Printf() (Queue -> LwRB -> Normal DMA),
 *           and mirrors to SEGGER SystemView when USE_SEGGER_SW == 1.
 */
#if (USE_SEGGER_SW == 1)
    #define RTG_PRINTF(...)    do { \
        if (system_init) { \
            SEGGER_SYSVIEW_PrintfHost(__VA_ARGS__); \
            (void)UartTx_Printf(__VA_ARGS__); \
        } else { \
            printf(__VA_ARGS__); \
        } \
    } while (0)
#else
    #define RTG_PRINTF(...)    do { \
        if (system_init) { \
            (void)UartTx_Printf(__VA_ARGS__); \
        } else { \
            printf(__VA_ARGS__); \
        } \
    } while (0)
#endif

/* Exported types ------------------------------------------------------------*/

/* Exported constants --------------------------------------------------------*/

/* Exported variables --------------------------------------------------------*/

/** @brief Set to true once drivers and RTOS subsystems are initialized */
extern volatile bool system_init;

/* Exported functions prototypes ---------------------------------------------*/

/**
 * @brief  Initializes application drivers, spawns FreeRTOS tasks, and starts
 *         the FreeRTOS scheduler (never returns under normal operation).
 */
void rtg_main(void);

#ifdef __cplusplus
}
#endif

#endif /* RTG_MAIN_H_ */
