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
//#include "FreeRTOS.h"
#include "uart_tx_def.h"
#include "lwrb.h"

/* Exported defines ----------------------------------------------------------*/

/* Exported macros -----------------------------------------------------------*/

/* Exported types ------------------------------------------------------------*/

/* Exported constants --------------------------------------------------------*/

/* Exported variables --------------------------------------------------------*/

/* Exported functions prototypes ---------------------------------------------*/
bool UartTx_Init(void);
bool UartTx_Send(const char *data, uint16_t len);
lwrb_t* UartTx_Lwrb_GetHandle(void);

#ifdef __cplusplus
}
#endif

#endif /* UART_TX_H_ */
