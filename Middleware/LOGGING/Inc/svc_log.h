/*
 * svc_logging.h
 *
 *  Created on: 02-Dec-2026
 *      Author: Arvind
 */

#ifndef SVC_LOG_H_
#define SVC_LOG_H_

#include <stdint.h>

/* Logging levels */
typedef enum
{
    SVC_LOG_LEVEL_ERROR = 0,
    SVC_LOG_LEVEL_WARN,
    SVC_LOG_LEVEL_INFO,
    SVC_LOG_LEVEL_DEBUG

} SVC_LogLevel_t;

/* Logging service status */
typedef enum
{
    SVC_LOG_STATUS_OK = 0,
    SVC_LOG_STATUS_BUSY,
    SVC_LOG_STATUS_ERROR

} SVC_LogStatus_t;

/* Public API */
void SVC_Log_Init(SVC_LogLevel_t level);

void SVC_Log_SetLevel(SVC_LogLevel_t level);

SVC_LogStatus_t SVC_Log_Printf(
    SVC_LogLevel_t level,
    const char *module,
    const char *format,
    ...);

/* Convenience macros */
#define LOG_ERROR(module, ...) \
    ((void)SVC_Log_Printf(SVC_LOG_LEVEL_ERROR, module, __VA_ARGS__))

#define LOG_WARN(module, ...) \
    ((void)SVC_Log_Printf(SVC_LOG_LEVEL_WARN, module, __VA_ARGS__))

#define LOG_INFO(module, ...) \
    ((void)SVC_Log_Printf(SVC_LOG_LEVEL_INFO, module, __VA_ARGS__))

#define LOG_DEBUG(module, ...) \
    ((void)SVC_Log_Printf(SVC_LOG_LEVEL_DEBUG, module, __VA_ARGS__))


#endif /* SVC_LOG_H_ */
