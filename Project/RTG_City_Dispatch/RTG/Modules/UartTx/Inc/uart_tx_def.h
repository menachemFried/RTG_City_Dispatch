/**
 ******************************************************************************
 * @file           : uart_tx_def.h
 * @brief          : Shared constants, command IDs, and message structure
 *                   definitions for the UART TX subsystem.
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

/* Maximum payload size (in bytes) carried in a single queue message */
#define UART_TX_MAX_MSG_LEN          (256U)
/* Maximum number of messages buffered in the FreeRTOS TX command queue */
#define UART_TX_QUEUE_LEN             (32U)
/* Size (in bytes) of the LwRB circular ring buffer feeding Normal DMA */
#define UART_TX_RING_BUFF_SIZE      (4096U)
/* Total size (in bytes) of UartTx_QueueMsg_t (4B header + payload) */
#define UART_TX_TOTAL_MAX_MSG_LEN   (UART_TX_MAX_MSG_LEN + 4U)

/* Task and queue timing configuration */
#define UART_TX_TASK_NAME            "UartTxTask"
#define UART_TX_TASK_STACK_WORDS     (1000U)
#define UART_TX_TASK_PRIORITY        (1U)
#define UART_TX_QUEUE_WAIT_MS        (50U)

/* Exported macros -----------------------------------------------------------*/

/* Exported types ------------------------------------------------------------*/
/**
 * @brief Command identifiers processed by the UART TX gatekeeper task.
 */
typedef enum
{
    UART_TX_BAD_CMD  = 0U,
    UART_TX_CMD_PRINT,        /* Enqueue normal payload into LwRB for DMA transmission */
    UART_TX_CMD_FLUSH,        /* Barrier: transmit all prior buffered data before continuing */
    UART_TX_CMD_RESET,        /* Clear/reset the LwRB ring buffer */
    UART_TX_CMD_COUNT         /* Upper bound sentinel for command validation */
} UartTx_Cmd_t;

/**
 * @brief Queue message passed by copy to the UART TX gatekeeper task.
 *        Explicitly aligned so `data` starts at byte offset 4 with zero padding.
 */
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
