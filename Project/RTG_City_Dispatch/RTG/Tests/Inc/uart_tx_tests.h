/**
 ******************************************************************************
 * @file           : uart_tx_tests.h
 * @brief          : TDD test suite header for the UartTx module.
 ******************************************************************************
 */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef UART_TX_TESTS_H_
#define UART_TX_TESTS_H_

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include <stdbool.h>

/* Exported functions prototypes ---------------------------------------------*/

/**
 * @brief  Creates the UartTx TDD test runner task, recording the result of
 *         UartTx_Init() called during system startup in rtg_main().
 * @param  uart_tx_init_ok: Return value from UartTx_Init().
 * @retval true if the test runner task was created successfully.
 */
bool UartTxTests_Setup(bool uart_tx_init_ok);

#ifdef __cplusplus
}
#endif

#endif /* UART_TX_TESTS_H_ */
