/**
 ******************************************************************************
 * @file           : uart_tx_def.h
 * @brief          : Shared base definitions and types for the UART TX module.
 ******************************************************************************
 */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef UART_TX_DEF_H_
#define UART_TX_DEF_H_

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include <stdbool.h>
#include <stdint.h>

/* Exported defines ----------------------------------------------------------*/
#define UART_TX_MAX_MSG_LEN          (256U)
#define UART_TX_QUEUE_LEN             (32U)
#define UART_TX_RING_BUFF_SIZE      (4096U)
#define UART_TX_TOTAL_MAX_MSG_LEN   (UART_TX_MAX_MSG_LEN + 4U)

/* Exported macros -----------------------------------------------------------*/

/* Exported types ------------------------------------------------------------*/
typedef enum
{
    UART_TX_CMD_PRINT = 0U,   /* Enqueue normal payload into LwRB for DMA transmission */
    UART_TX_CMD_FLUSH,        /* Barrier: transmit all prior buffered data before continuing */
    UART_TX_CMD_RESET,        /* Clear/reset the LwRB ring buffer */
    UART_TX_CMD_COUNT         /* Upper bound sentinel for command validation */
} UartTx_Cmd_t;

typedef struct
{
    uint16_t cmd;                            /* Offset 0..1 (2B): command ID from UartTx_Cmd_t */
    uint16_t len;                            /* Offset 2..3 (2B): active payload length (0..256) */
    uint8_t  data[UART_TX_MAX_MSG_LEN];      /* Offset 4..259 (256B): 4-byte aligned payload buffer */
} UartTx_QueueMsg_t;

/* Exported constants --------------------------------------------------------*/

/* Exported variables --------------------------------------------------------*/

/* Exported functions prototypes ---------------------------------------------*/

#ifdef __cplusplus
}
#endif

#endif /* UART_TX_DEF_H_ */
