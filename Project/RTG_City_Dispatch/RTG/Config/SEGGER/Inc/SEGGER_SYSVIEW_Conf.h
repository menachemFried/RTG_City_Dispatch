/*********************************************************************
*                   (c) SEGGER Microcontroller GmbH                  *
*                        The Embedded Experts                        *
*                           www.segger.com                           *
**********************************************************************
*                                                                    *
*         SEGGER SystemView  * Real-time application analysis        *
*              https://github.com/SEGGERMicro/SystemView             *
*                                                                    *
**********************************************************************

---------------------------END-OF-HEADER------------------------------

Purpose : Project-owned SEGGER SystemView configuration override (placed
          under RTG/Config so CubeMX regenerations cannot overwrite it).
          Deviations from SEGGER_SYSVIEW_ConfDefaults.h belong here.
*/

#ifndef SEGGER_SYSVIEW_CONF_H
#define SEGGER_SYSVIEW_CONF_H

/*********************************************************************
*
*       Defines, configurable
*
**********************************************************************
*/
#if !(defined SEGGER_SYSVIEW_SECTION) && (defined SEGGER_RTT_BUFFER_SECTION)
  #define SEGGER_SYSVIEW_SECTION                  SEGGER_RTT_BUFFER_SECTION
#endif

/* Larger RTT up-buffer for burst tracing across 27 FreeRTOS tasks */
#define SEGGER_SYSVIEW_RTT_BUFFER_SIZE          2048

/* Default is 8, but this project creates 27 FreeRTOS tasks */
#define SYSVIEW_FREERTOS_MAX_NOF_TASKS          32

/* Format %s on the target so SystemView Terminal prints strings instead of "%s" */
#define SEGGER_SYSVIEW_PRINTF_IMPLICIT_FORMAT   1

#endif  // SEGGER_SYSVIEW_CONF_H

/*************************** End of file ****************************/
