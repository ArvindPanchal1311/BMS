/*
 * app_main.h
 *
 *  Created on: 02-Dec-2026
 *      Author: Arvind
 */

#ifndef INC_APP_MAIN_H_
#define INC_APP_MAIN_H_



#define BQ41Z90_CMD_FW_VERSION    0x02U
#define BQ41Z90_CMD_CHEM_ID       0x06U
#define BQ41Z90_I2C_ADDRESS       0x0BU

void APP_Main_Init(void);
void APP_Main_Process(void);

//device address scanning
void APP_SMBUS_Scan(void);

#endif /* INC_APP_MAIN_H_ */
