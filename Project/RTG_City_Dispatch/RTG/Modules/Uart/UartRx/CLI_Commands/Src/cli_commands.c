/**
 ******************************************************************************
 * @file           : cli_commands.c
 * @brief          : FreeRTOS-Plus-CLI command definitions and callbacks for
 *                   the City Dispatch project ("stats", "net", "test").
 *
 * Note: During the UartRx / CLI development stage, each command callback acts
 * as a placeholder that echoes back the received command (and optional
 * parameters). Real module integrations (City Log stats, LwIP on-the-fly UDP
 * configuration, and test runner) will be plugged in as those modules are built.
 ******************************************************************************
 */

/* Includes ------------------------------------------------------------------*/
#include "cli_commands.h"
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include "FreeRTOS.h"
#include "FreeRTOS_CLI.h"
#include "task.h"
#include "uart_rx.h"

/* Private defines -----------------------------------------------------------*/

/* Private macros ------------------------------------------------------------*/

/* Private typedef -----------------------------------------------------------*/

/* Private constants ---------------------------------------------------------*/

/* Private function prototypes -----------------------------------------------*/


/**
 * @brief  CLI callback for the "stats" command.
 *         Prints City Log event counters per department (Police, Fire,
 *         Ambulance, Maintenance), severity breakdown, and queue depths.
 * @param  p_write_buffer:   Output buffer provided by FreeRTOS-Plus-CLI.
 * @param  write_buffer_len: Capacity of `p_write_buffer` in bytes.
 * @param  p_command_string: Full command string entered by the user.
 * @retval pdTRUE if more output chunks follow, pdFALSE when finished.
 */
static BaseType_t prv_Stats_Command_Func(char *p_write_buffer,
                                         size_t write_buffer_len,
                                         const char *p_command_string);

/**
 * @brief  CLI callback for the "net" command.
 *         Displays LwIP status (link, IP, MAC, UDP port, packet counters) or
 *         updates UDP network settings on the fly (e.g. "net ip <addr>",
 *         "net port <port>").
 * @param  p_write_buffer:   Output buffer provided by FreeRTOS-Plus-CLI.
 * @param  write_buffer_len: Capacity of `p_write_buffer` in bytes.
 * @param  p_command_string: Full command string entered by the user.
 * @retval pdTRUE if more output chunks follow, pdFALSE when finished.
 */
static BaseType_t prv_Net_Command_Func(char *p_write_buffer,
                                       size_t write_buffer_len,
                                       const char *p_command_string);

/**
 * @brief  CLI callback for the "test" command.
 *         Runs verification / TDD test suites on demand (e.g. "test" or
 *         "test <suite>").
 * @param  p_write_buffer:   Output buffer provided by FreeRTOS-Plus-CLI.
 * @param  write_buffer_len: Capacity of `p_write_buffer` in bytes.
 * @param  p_command_string: Full command string entered by the user.
 * @retval pdTRUE if more output chunks follow, pdFALSE when finished.
 */
static BaseType_t prv_Test_Command_Func(char *p_write_buffer,
                                        size_t write_buffer_len,
                                        const char *p_command_string);

/* Command Definitions -------------------------------------------------------*/


/* Descriptor for "stats" command (0 expected parameters; change to -1 if adding subcommands) */
static const CLI_Command_Definition_t cli_cmd_stats_def =
{
    "stats",
    "\r\nstats:\r\n Displays City Dispatch event statistics per department\r\n",
    prv_Stats_Command_Func,
    0
};

/* Descriptor for "net" command (-1 allows variable parameters: "net", "net ip <x>", "net port <n>") */
static const CLI_Command_Definition_t cli_cmd_net_def =
{
    "net",
    "\r\nnet [ip <addr> | port <num>]:\r\n Displays or updates LwIP UDP settings on the fly\r\n",
    prv_Net_Command_Func,
    -1
};

/* Descriptor for "test" command (-1 allows optional suite name: "test" or "test <suite>") */
static const CLI_Command_Definition_t cli_cmd_test_def =
{
    "test",
    "\r\ntest [suite]:\r\n Runs verification test suite(s)\r\n",
    prv_Test_Command_Func,
    -1
};

/* Private variables ---------------------------------------------------------*/

/* Exported functions --------------------------------------------------------*/

/**
 * @brief  Registers "stats", "net", and "test" with FreeRTOS-Plus-CLI.
 * @retval true if all commands registered successfully, false on error or re-init.
 */
bool CLI_Commands_Init(void)
{
    static bool initialized = false;

    if (initialized != false)
    {
        return false;
    }

    /* Register all the command line commands defined immediately above. */
    FreeRTOS_CLIRegisterCommand( &cli_cmd_stats_def );
    FreeRTOS_CLIRegisterCommand( &cli_cmd_net_def );
    FreeRTOS_CLIRegisterCommand( &cli_cmd_test_def );

    initialized = true;
    return initialized;
}

/* Private functions ---------------------------------------------------------*/


static BaseType_t prv_Stats_Command_Func(char *p_write_buffer,
                                         size_t write_buffer_len,
                                         const char *p_command_string)
{
    /* To avoid warnings */
    (void)p_write_buffer;
    (void)write_buffer_len;
    (void)p_command_string;

    BaseType_t xReturn = pdTRUE;

    /* Check pointers */
    configASSERT(p_write_buffer);
    configASSERT(p_command_string);

    /* Ensure the buffer leaves space for the \0. */
    configASSERT( write_buffer_len > 1 );

    /* Ensure there is always a null terminator after each character written. */
    memset((void *)p_write_buffer, (int)0x00, (size_t)write_buffer_len );

    snprintf(p_write_buffer, write_buffer_len,
             "Stats Command has received\r\nDropped CLI cmds: %lu\r\nDropped CLI chars: %lu\r\n",
             (unsigned long)UartRx_GetDroppedCmdCount(),
             (unsigned long)UartRx_GetDroppedCharCount());

    /* Command execution is complete */
    xReturn = pdFALSE;

    return xReturn;
}

static BaseType_t prv_Net_Command_Func(char *p_write_buffer,
                                       size_t write_buffer_len,
                                       const char *p_command_string)
{
    /* To avoid warnings */
    (void)p_write_buffer;
    (void)write_buffer_len;
    (void)p_command_string;

    BaseType_t xReturn = pdTRUE;

    /* Check pointers */
    configASSERT(p_write_buffer);
    configASSERT(p_command_string);

    /* Ensure the buffer leaves space for the \0. */
    configASSERT( write_buffer_len > 1 );

    /* Ensure there is always a null terminator after each character written. */
    memset((void *)p_write_buffer, (int)0x00, (size_t)write_buffer_len );

    snprintf(p_write_buffer, write_buffer_len, "Net Command has received\r\n");

    /* Command execution is complete */
    xReturn = pdFALSE;

    return xReturn;
}

static BaseType_t prv_Test_Command_Func(char *p_write_buffer,
                                        size_t write_buffer_len,
                                        const char *p_command_string)
{
    /* To avoid warnings */
    (void)p_write_buffer;
    (void)write_buffer_len;
    (void)p_command_string;

    BaseType_t xReturn = pdTRUE;

    /* Check pointers */
    configASSERT(p_write_buffer);
    configASSERT(p_command_string);

    /* Ensure the buffer leaves space for the \0. */
    configASSERT( write_buffer_len > 1 );

    /* Ensure there is always a null terminator after each character written. */
    memset((void *)p_write_buffer, (int)0x00, (size_t)write_buffer_len );

    snprintf(p_write_buffer, write_buffer_len, "Test Command has received\r\n");

    /* Command execution is complete */
    xReturn = pdFALSE;

    return xReturn;
}
