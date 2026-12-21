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
 * @brief  Initializes UartTx under test and creates the TDD test runner task.
 *         Call before vTaskStartScheduler().
 * @retval true if the test runner task was created successfully.
 */
bool UartTxTests_Setup(void);

#ifdef __cplusplus
}
#endif

#endif /* UART_TX_TESTS_H_ */
