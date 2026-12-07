/*
 * cli.h
 *
 *  Created on: 01-Dec-2026
 *      Author: Arvind
 */

#ifndef SVC_CLI_H_
#define SVC_CLI_H_

#include <stdint.h>
#include <stdbool.h>

/* Application command handler */

typedef bool (*SVC_CLI_CommandHandler_t)(const char *command);

/* Initialize CLI parser */

void SVC_CLI_Init(void);

/* Register application command handler */

void SVC_CLI_SetCommandHandler(
    SVC_CLI_CommandHandler_t handler
);

/* Process received UART data */

void SVC_CLI_Process(void);


#endif /* SVC_CLI_H_ */
