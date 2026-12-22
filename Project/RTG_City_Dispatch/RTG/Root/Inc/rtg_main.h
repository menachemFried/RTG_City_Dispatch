/*
 * rtg_main.h
 *
 * Application entry point. Called from main() (USER CODE BEGIN 2)
 * after CubeMX has initialised the clocks and peripherals.
 */

#ifndef INC_RTG_MAIN_H_
#define INC_RTG_MAIN_H_

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include "FreeRTOS.h"

extern bool system_init;


/* Set to 1 to boot directly into the UartTx TDD test runner, 0 for normal app */
#define RTG_RUN_UART_TX_TESTS      (1)

#if (USE_SEGGER_SW == 1)
	#include "SEGGER_SYSVIEW.h"
	extern volatile uint8_t sysview_init;

	#define RTG_PRINTF(...)    do { \
		if (system_init) { \
			SEGGER_SYSVIEW_PrintfHost(__VA_ARGS__); \
			UartTx_Printf(__VA_ARGS__); \
		} else { \
			printf(__VA_ARGS__); \
		} \
	} while (0)
#else
	#define RTG_PRINTF(...)    do { \
		if (system_init) { \
			UartTx_Printf(__VA_ARGS__); \
		} else { \
			printf(__VA_ARGS__); \
		} \
	} while (0)
#endif

void rtg_main(void);

#endif /* INC_RTG_MAIN_H_ */
