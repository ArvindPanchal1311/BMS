/*
 * cli.h
 *
 *  Created on: 01-Dec-2026
 *      Author: Arvind
 */

#ifndef SVC_CLI_H_
#define SVC_CLI_H_

#include <stdint.h>

/* Initialize CLI parser */
void SVC_CLI_Init(void);

/* Process received UART data */
void SVC_CLI_Process(void);


#endif /* SVC_CLI_H_ */
