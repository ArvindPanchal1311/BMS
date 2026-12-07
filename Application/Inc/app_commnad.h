/*
 * app_commnad.h
 *
 *  Created on: 04-Dec-2026
 *      Author: Arvind
 */

#ifndef INC_APP_COMMNAD_H_
#define INC_APP_COMMNAD_H_

#include <stdbool.h>

/* Application command interface */

bool APP_Command_Execute(const char *command);

void APP_Command_Process(void);

#endif /* INC_APP_COMMNAD_H_ */

