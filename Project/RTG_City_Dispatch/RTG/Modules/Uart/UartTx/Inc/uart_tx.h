/**
 ******************************************************************************
 * @file           : uart_tx.h
 * @brief          : Header for uart_tx.c file.
 ******************************************************************************
 */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef UART_TX_H_
#define UART_TX_H_

#ifdef __cplusplus
extern "C" {
#endif


/* Includes ------------------------------------------------------------------*/
#include <stdbool.h>
#include <stdint.h>
#include "lwrb.h"
#include "uart_tx_def.h"

/* Exported defines ----------------------------------------------------------*/

/* Exported macros -----------------------------------------------------------*/

/* Exported types ------------------------------------------------------------*/

/* Exported constants --------------------------------------------------------*/

/* Exported variables --------------------------------------------------------*/

/* Exported functions prototypes ---------------------------------------------*/

/**
 * @brief  Initializes the UART TX subsystem (LwRB, queue, semaphore, and task).
 * @retval true if all resources initialized successfully, false otherwise.
 */
bool UartTx_Init(void);

/**
 * @brief  Thread-safe printf-style formatted output over UART DMA TX.
 *         Formats variable arguments into a stack buffer via vsnprintf()
 *         (zero dynamic heap allocation) and forwards the result to UartTx_Send().
 * @param  format: Null-terminated printf format string (must not be NULL).
 * @param  ...:    Variable arguments matching `format`.
 * @retval true if formatted and enqueued successfully, false otherwise.
 */
bool UartTx_Printf(const char *format, ...) __attribute__((format(printf, 1, 2)));

/**
 * @brief  Thread-safe API to enqueue a text or raw binary buffer for UART DMA TX.
 *         Copies exactly `len` bytes verbatim (including any embedded 0x00 bytes).
 * @param  data: Pointer to the source buffer to send (must not be NULL).
 * @param  len:  Number of bytes to transmit (1 .. UART_TX_MAX_MSG_LEN).
 * @retval true if enqueued successfully, false on invalid arguments or error.
 */
bool UartTx_Send(const char *data, uint16_t len);


/**
 * @brief  Returns a pointer to the internal LwRB ring buffer instance.
 * @retval Pointer to the module's lwrb_t structure.
 */
lwrb_t* UartTx_Lwrb_GetHandle(void);

#ifdef __cplusplus
}
#endif

#endif /* UART_TX_H_ */
