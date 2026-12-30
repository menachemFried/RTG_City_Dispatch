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
#define UART_RX_DMA_BUFF_SIZE            (1024U)

/* Maximum length (in bytes) of a single CLI command line (including '\0') */
#define UART_RX_MAX_CMD_LEN                (64U)

/* Maximum number of completed CLI commands buffered in the command queue */
#define UART_RX_CMD_QUEUE_LEN              (16U)

/* Bits per UART frame in 8N1 mode (1 start + 8 data + 1 stop) */
#define UART_RX_BITS_PER_BYTE              (10UL)

/* Safety margin (ms) reserved below the floored fill time */
#define UART_RX_DMA_SAFETY_MARGIN_MS       (1UL)

/* Conservative time (ms) to fill the entire circular DMA buffer (rounded down).
 * Example: (512 * 10 * 1000) / 921600 = 5.55 ms -> floor = 5 ms */
#define UART_RX_DMA_FILL_TIME_MS(baudrate) ((UART_RX_DMA_BUFF_SIZE * UART_RX_BITS_PER_BYTE * 1000UL) / (baudrate))

/* Safe queue-wait budget (ms) per DMA wakeup (fill time - safety margin) */
#define UART_RX_QUEUE_WAIT_MS(baudrate)    (((UART_RX_DMA_FILL_TIME_MS(baudrate) / 2UL) > UART_RX_DMA_SAFETY_MARGIN_MS) \
                                            ? ((UART_RX_DMA_FILL_TIME_MS(baudrate) / 2UL) - UART_RX_DMA_SAFETY_MARGIN_MS) \
                                            : 0UL)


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
 * @brief Queue message passed by copy to the CLI command execution task.
 */
typedef struct
{
    uint16_t cmd;                         /* Offset 0..1 (2B): command ID from UartRx_Cmd_t */
    uint16_t len;                         /* Offset 2..3 (2B): active payload length (0..127) */
    char     data[UART_RX_MAX_CMD_LEN];   /* Offset 4..131 (128B): null-terminated command string */
} UartRx_QueueMsg_t;


/* Exported constants --------------------------------------------------------*/

/* Exported variables --------------------------------------------------------*/

/* Exported functions prototypes ---------------------------------------------*/

#ifdef __cplusplus
}
#endif

#endif /* UART_RX_DEF_H_ */
