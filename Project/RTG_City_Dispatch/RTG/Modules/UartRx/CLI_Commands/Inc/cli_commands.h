/**
 ******************************************************************************
 * @file           : cli_commands.h
 * @brief          : Header for cli_commands.c file.
 *                   Registers application CLI commands with FreeRTOS-Plus-CLI.
 ******************************************************************************
 */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef CLI_COMMANDS_H_
#define CLI_COMMANDS_H_

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include <stdbool.h>

/* Exported defines ----------------------------------------------------------*/

#define cliNEW_LINE     "\r\n"

/* Exported macros -----------------------------------------------------------*/

/* Exported types ------------------------------------------------------------*/

/* Exported constants --------------------------------------------------------*/

/* Exported variables --------------------------------------------------------*/

/* Exported functions prototypes ---------------------------------------------*/

/**
 * @brief  Registers "stats", "net", and "test" with FreeRTOS-Plus-CLI.
 * @retval true if all commands registered successfully, false on error or re-init.
 */
bool CLI_Commands_Init(void);

#ifdef __cplusplus
}
#endif

#endif /* CLI_COMMANDS_H_ */
