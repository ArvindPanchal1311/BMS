/*
 * svc_logging.c
 *
 *  Created on: 02-Dec-2026
 *      Author: Arvind
 */


#include "svc_log.h"

#include "drv_uart_dma.h"

#include <stdio.h>
#include <stdarg.h>
#include <string.h>

/* Max size of one formatted log line (UART driver queues whole lines) */
#define SVC_LOG_BUFFER_SIZE    256U

static SVC_LogLevel_t log_level = SVC_LOG_LEVEL_DEBUG;

static const char *SVC_Log_GetLevelString(
    SVC_LogLevel_t level)
{
    switch (level)
    {
        case SVC_LOG_LEVEL_ERROR:
            return "ERROR";

        case SVC_LOG_LEVEL_WARN:
            return "WARN";

        case SVC_LOG_LEVEL_INFO:
            return "INFO";

        case SVC_LOG_LEVEL_DEBUG:
            return "DEBUG";

        default:
            return "UNKNOWN";
    }
}

void SVC_Log_Init(SVC_LogLevel_t level)	//Set log level at init
{
    log_level = level;
}

void SVC_Log_SetLevel(SVC_LogLevel_t level)	//Set log level at run time
{
    log_level = level;
}

SVC_LogStatus_t SVC_Log_Printf(
    SVC_LogLevel_t level,
    const char *module,
    const char *format,
    ...)
{
    char buffer[SVC_LOG_BUFFER_SIZE];

    int length;
    va_list args;

    if ((module == NULL) || (format == NULL))
    {
        return SVC_LOG_STATUS_ERROR;
    }

    /* Ignore messages below configured log level */
    if (level > log_level)
    {
        return SVC_LOG_STATUS_OK;
    }

    length = snprintf(
        buffer,
        sizeof(buffer),
        "[%s][%s] ",
        SVC_Log_GetLevelString(level),
        module);

    if ((length < 0) || (length >= sizeof(buffer)))
    {
        return SVC_LOG_STATUS_ERROR;
    }

    va_start(args, format);

    int message_length = vsnprintf(
        &buffer[length],
        sizeof(buffer) - (size_t)length,
        format,
        args);

    va_end(args);

    if (message_length < 0)
    {
        return SVC_LOG_STATUS_ERROR;
    }

    if ((size_t)message_length >=
        (sizeof(buffer) - (size_t)length))
    {
        return SVC_LOG_STATUS_ERROR;
    }

    length += message_length;

    if ((size_t)length + 2U > sizeof(buffer))
    {
        return SVC_LOG_STATUS_ERROR;
    }

    buffer[length++] = '\r';
    buffer[length++] = '\n';
    buffer[length] = '\0';

    HAL_StatusTypeDef status = DRV_UART_DMA_Write(buffer);

    if (status == HAL_OK)
    {
        return SVC_LOG_STATUS_OK;
    }

    if (status == HAL_BUSY)
    {
        return SVC_LOG_STATUS_BUSY;
    }

    return SVC_LOG_STATUS_ERROR;
}

