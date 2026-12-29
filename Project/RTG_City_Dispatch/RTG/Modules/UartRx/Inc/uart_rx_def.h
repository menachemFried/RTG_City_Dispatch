/**
 ******************************************************************************
 * @file           : uart_rx_def.h
 * @brief          : Shared constants and configuration definitions for the
 *                   UART RX and CLI subsystem.
 ******************************************************************************
 */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef UART_RX_DEF_H_
#define UART_RX_DEF_H_

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include <stdint.h>

/* Exported defines ----------------------------------------------------------*/

/* Size (in bytes) of the Circular DMA RX buffer.
 * MUST be a multiple of 32 bytes for Cortex-M7 D-Cache line alignment. */
#define UART_RX_DMA_BUFF_SIZE        (512U)

///* Maximum length (in bytes) of a single CLI command line (including '\0') */
//#define UART_RX_MAX_CMD_LEN          (128U)

/* Maximum number of completed CLI commands buffered in the command queue */
#define UART_RX_CMD_QUEUE_LEN        (8U)

///* Maximum payload size (in bytes) carried in a single queue message */
//#define UART_RX_MAX_MSG_LEN          (256U)

/* Maximum number of messages buffered in the FreeRTOS RX command queue */
#define UART_RX_QUEUE_LEN             (32U)

///* Size (in bytes) of the LwRB circular ring buffer feeding Normal DMA */
//#define UART_RX_RING_BUFF_SIZE      (4096U)




/* Interactive CLI prompt string printed after each command */
#define UART_RX_PROMPT               "> "

/* UART RX DMA & line-editor task configuration (higher priority than CLI task
 * so DMA draining and terminal Echo stay responsive during slow commands) */
#define UART_RX_TASK_NAME            "UartRxTask"
#define UART_RX_TASK_STACK_WORDS     (1000U)
#define UART_RX_TASK_PRIORITY        (2U)

/* CLI command execution task configuration */
#define UART_RX_CMD_TASK_NAME        "CliCmdTask"
#define UART_RX_CMD_TASK_STACK_WORDS (1000U)
#define UART_RX_CMD_TASK_PRIORITY    (1U)

/* Exported macros -----------------------------------------------------------*/

/* Exported types ------------------------------------------------------------*/

/**
 * @brief Command identifiers processed by the UART RX gatekeeper task.
 */
typedef enum
{
    UART_RX_CMD_COMMAND  = 0U,
    UART_RX_CMD_STATS,
    UART_RX_CMD_NET,
	UART_RX_CMD_TEST,
    UART_RX_CMD_COUNT         /* Upper bound sentinel for command validation */
} UartRx_Cmd_t;



/**
 * @brief Queue message passed by copy to the UART RX CMD task.
 *        Explicitly aligned so `data` starts at byte offset 4 with zero padding.
 */
typedef struct
{
    uint16_t cmd;                            /* Offset 0..1 (2B): command ID from UartTx_Cmd_t */
    uint16_t len;                            /* Offset 2..3 (2B): active payload length (0..256) */
    char  data[UART_RX_MAX_MSG_LEN];      /* Offset 4..259 (256B): 4-byte aligned payload buffer */
} UartRx_QueueMsg_t;


/* Exported constants --------------------------------------------------------*/

/* Exported variables --------------------------------------------------------*/

/* Exported functions prototypes ---------------------------------------------*/

#ifdef __cplusplus
}
#endif

#endif /* UART_RX_DEF_H_ */
