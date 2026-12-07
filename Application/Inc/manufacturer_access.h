/*
 * manufacturer_access.h
 *
 *  Created on: 04-Dec-2026
 *      Author: Arvind
 */


#ifndef INC_MANUFACTURER_ACCESS_H_
#define INC_MANUFACTURER_ACCESS_H_

#include "main.h"
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Application configuration */

#define APP_CHEM_RESPONSE_SIZE          4U
#define APP_FW_VERSION_RESPONSE_SIZE    11U


/* Chemistry ID response */

extern volatile uint8_t chemReadDone;
extern volatile HAL_StatusTypeDef chemReadStatus;

extern uint8_t chemResponse[APP_CHEM_RESPONSE_SIZE];
extern uint16_t chemResponseLength;

extern volatile uint16_t chemID;

/* Firmware Version response */

extern volatile uint8_t fwVerReadDone;
extern volatile HAL_StatusTypeDef fwVerReadStatus;

extern uint8_t fwVerResponse[APP_FW_VERSION_RESPONSE_SIZE];
extern uint16_t fwVerResponseLength;

extern volatile uint16_t fwVersion;


/* Callback declarations */

void BQ_FWVersionCallback(
    HAL_StatusTypeDef status,
    const uint8_t *data,
    uint16_t length,
    void *context
);

void BQ_ChemIDCallback(
    HAL_StatusTypeDef status,
    const uint8_t *data,
    uint16_t length,
    void *context
);


#ifdef __cplusplus
}
#endif

#endif /* INC_MANUFACTURER_ACCESS_H_ */

