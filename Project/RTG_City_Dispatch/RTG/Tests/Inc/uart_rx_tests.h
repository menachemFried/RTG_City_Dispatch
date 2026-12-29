/**
 ******************************************************************************
 * @file           : uart_rx_tests.h
 * @brief          : TDD test suite header for the UartRx / CLI module.
 ******************************************************************************
 */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef UART_RX_TESTS_H_
#define UART_RX_TESTS_H_

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include <stdbool.h>

/* Exported functions prototypes ---------------------------------------------*/

/**
 * @brief  Creates the UartRx TDD test runner task, recording the result of
 *         UartRx_Init() called during system startup in rtg_main().
 * @param  uart_rx_init_ok: Return value from UartRx_Init().
 * @retval true if the test runner task was created successfully.
 */
bool UartRxTests_Setup(bool uart_rx_init_ok);

#ifdef __cplusplus
}
#endif

#endif /* UART_RX_TESTS_H_ */
