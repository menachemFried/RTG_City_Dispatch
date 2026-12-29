/**
 ******************************************************************************
 * @file           : uart_rx.h
 * @brief          : Header for uart_rx.c file.
 ******************************************************************************
 */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef UART_RX_H_
#define UART_RX_H_

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include <stdbool.h>
#include <stdint.h>
#include "uart_rx_def.h"


/* Exported defines ----------------------------------------------------------*/

/* Exported macros -----------------------------------------------------------*/

/* Exported types ------------------------------------------------------------*/

/* Exported constants --------------------------------------------------------*/

/* Exported variables --------------------------------------------------------*/

extern uint8_t uart_rx_dma_buff[UART_RX_DMA_BUFF_SIZE];

/* Exported functions prototypes ---------------------------------------------*/

/**
 * @brief  Initializes the UART RX subsystem in dependency order:
 *         Binary Semaphore -> Command Queue -> CLI Commands -> Circular DMA RX
 *         -> Tasks (UartRx_Task + UartRx_ProcessCmdTask).
 * @retval true if all resources initialized successfully, false otherwise.
 */
bool UartRx_Init(void);



bool UartRx_StartDma(void);


/**
 * @brief  Processes a slice of raw incoming UART bytes by passing each byte
 *         in order to UartRx_ProcessChar().
 * @param  data: Pointer to the incoming byte slice (must not be NULL).
 * @param  len:  Number of bytes in `data` (ignored if 0).
 */
void UartRx_ProcessData(const uint8_t *data, uint16_t len);

/**
 * @brief  Processes a single incoming UART byte for the CLI line editor.
 *         Uses isprint() for printable characters (with Echo via UartTx_Send),
 *         handles Backspace/DEL and Ctrl+C, and upon Enter ('\r' / '\n') pushes
 *         the completed null-terminated command line non-blocking (timeout = 0)
 *         to the CLI command queue for UartRx_ProcessCmdTask to execute.
 * @param  rx_char: Single incoming UART byte to process.
 */
void UartRx_ProcessChar(uint8_t rx_char);


#ifdef __cplusplus
}
#endif

#endif /* UART_RX_H_ */
