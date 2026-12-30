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
#include <stddef.h>
#include "FreeRTOS.h"
#include "uart_rx_def.h"


/* Exported defines ----------------------------------------------------------*/

/* Exported macros -----------------------------------------------------------*/

/* Exported types ------------------------------------------------------------*/

/* Exported constants --------------------------------------------------------*/

/* Exported variables --------------------------------------------------------*/

extern uint8_t uart_rx_dma_buff[UART_RX_DMA_BUFF_SIZE];
extern volatile size_t last_dma_read_pos;

/* Exported functions prototypes ---------------------------------------------*/

/**
 * @brief  Initializes all UART RX module resources in dependency order:
 *         Binary Semaphore -> Command Queue -> CLI Commands -> Circular DMA RX
 *         -> Tasks (UartRx_Task + UartRx_ProcessCmdTask).
 * @retval true if initialization succeeded, false on any error or re-init.
 */
bool UartRx_Init(void);


/**
 * @brief  Starts or restarts USART3 Circular DMA reception to IDLE and resets
 *         the tracked read position to 0.
 * @retval true if HAL_UARTEx_ReceiveToIdle_DMA() succeeded, false otherwise.
 */
bool UartRx_StartDma(void);


/**
 * @brief  Processes a slice of raw incoming UART bytes by passing each byte
 *         in order to UartRx_ProcessChar() with the shared wait deadline.
 * @param  data:               Pointer to the incoming byte slice (must not be NULL).
 * @param  len:                Number of bytes in `data` (ignored if 0).
 * @param  wait_deadline_tick: FreeRTOS tick deadline capping total queue-wait
 *                             time across this entire DMA wakeup.
 */
void UartRx_ProcessData(const uint8_t *data, uint16_t len, TickType_t wait_deadline_tick);

/**
 * @brief  Processes a single incoming UART byte for the CLI line editor.
 *         Enqueues completed null-terminated command lines using the remaining
 *         time left in `wait_deadline_tick` (non-blocking once expired).
 * @param  chr:                Single incoming UART byte to process.
 * @param  wait_deadline_tick: FreeRTOS tick deadline capping total queue-wait
 *                             time across this entire DMA wakeup.
 */
void UartRx_ProcessChar(uint8_t chr, TickType_t wait_deadline_tick);

/**
 * @brief  Returns the number of completed CLI commands dropped because the
 *         command queue remained full past the wakeup wait budget.
 * @retval Total dropped command count since boot.
 */
uint32_t UartRx_GetDroppedCmdCount(void);

/**
 * @brief  Returns the number of printable characters dropped because the
 *         command line buffer reached UART_RX_MAX_CMD_LEN - 1.
 * @retval Total dropped character count since boot.
 */
uint32_t UartRx_GetDroppedCharCount(void);


#ifdef __cplusplus
}
#endif

#endif /* UART_RX_H_ */
