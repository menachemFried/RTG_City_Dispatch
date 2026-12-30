/*
 * io_tools.c
 *
 *  Created on: 15 Nov 2026
 *      Author: leah
 */
#include "usart.h"
#include "FreeRTOS.h"
#include "task.h"
#include "rtg_main.h"
#include <stdio.h>

extern UART_HandleTypeDef huart3;

int __io_putchar(int ch)
{
	HAL_UART_Transmit(&huart3, (uint8_t *)&ch, 1, 0xFFFF);
	return ch;
}

int _write(int file, char *ptr, int len)
{
	(void) file;  /* Not used, avoid warning */

	if ((ptr == NULL) || (len <= 0))
	{
		return 0;
	}

	HAL_UART_Transmit(&huart3, (uint8_t *)ptr, len, 0xFFFF);
	return len;
}

void vPrintString( const char *pcString )
{
    if (pcString == NULL)
    {
        return;
    }

    RTG_PRINTF("%s", pcString);
}
