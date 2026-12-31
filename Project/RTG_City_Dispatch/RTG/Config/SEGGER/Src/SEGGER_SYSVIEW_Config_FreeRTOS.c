/*********************************************************************
*                    SEGGER Microcontroller GmbH                     *
*                        The Embedded Experts                        *
**********************************************************************
*
* File    : SEGGER_SYSVIEW_Config_FreeRTOS.c
* Purpose : Project-owned SystemView setup for FreeRTOS on STM32F756ZG.
*           Placed under RTG/Config so CubeMX regenerations do not
*           overwrite it; the copy under Middlewares/.../Sample/ is
*           excluded from the build in .cproject.
*/
#include "FreeRTOS.h"
#include "SEGGER_SYSVIEW.h"

extern const SEGGER_SYSVIEW_OS_API SYSVIEW_X_OS_TraceAPI;

/*********************************************************************
*
*       Defines, configurable
*
**********************************************************************
*/
/* The application name to be displayed in SystemViewer */
#define SYSVIEW_APP_NAME        "RTG City Dispatch"

/* The target device name */
#define SYSVIEW_DEVICE_NAME     "STM32F756ZG"

/* Frequency of the timestamp. Must match SEGGER_SYSVIEW_GET_TIMESTAMP in SEGGER_SYSVIEW_Conf.h */
#define SYSVIEW_TIMESTAMP_FREQ  (configCPU_CLOCK_HZ)

/* System Frequency */
#define SYSVIEW_CPU_FREQ        configCPU_CLOCK_HZ

/* The lowest RAM address used for IDs (pointers) */
#define SYSVIEW_RAM_BASE        (0x20000000)

/*********************************************************************
*
*       _cbSendSystemDesc()
*
*  Function description
*    Sends SystemView description strings.
*/
static void _cbSendSystemDesc(void) {
  SEGGER_SYSVIEW_SendSysDesc("N="SYSVIEW_APP_NAME",D="SYSVIEW_DEVICE_NAME",O=FreeRTOS");
  SEGGER_SYSVIEW_SendSysDesc("I#15=SysTick");
}

/*********************************************************************
*
*       Global functions
*
**********************************************************************
*/
void SEGGER_SYSVIEW_Conf(void) {
  SEGGER_SYSVIEW_Init(SYSVIEW_TIMESTAMP_FREQ, SYSVIEW_CPU_FREQ,
                      &SYSVIEW_X_OS_TraceAPI, _cbSendSystemDesc);
  SEGGER_SYSVIEW_SetRAMBase(SYSVIEW_RAM_BASE);

#if SEGGER_SYSVIEW_START_ON_INIT
  SEGGER_SYSVIEW_Start();
#endif
}

/*************************** End of file ****************************/
