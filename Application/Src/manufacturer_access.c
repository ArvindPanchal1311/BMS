/*
 * manufacturer_access.c
 *
 *  Created on: 04-Dec-2026
 *      Author: Arvind
 */

#include "manufacturer_access.h"

#include <string.h>

/* Chemistry ID response variables */

volatile uint8_t chemReadDone = 0U;
volatile HAL_StatusTypeDef chemReadStatus = HAL_ERROR;

uint8_t chemResponse[APP_CHEM_RESPONSE_SIZE];
uint16_t chemResponseLength = 0U;

volatile uint16_t chemID = 0U;

/* Firmware Version response variables */

volatile uint8_t fwVerReadDone = 0U;
volatile HAL_StatusTypeDef fwVerReadStatus = HAL_ERROR;

uint8_t fwVerResponse[APP_FW_VERSION_RESPONSE_SIZE];
uint16_t fwVerResponseLength = 0U;

volatile uint16_t fwVersion = 0U;


/* Firmware Version Read callback */

void BQ_FWVersionCallback(
    HAL_StatusTypeDef status,
    const uint8_t *data,
    uint16_t length,
    void *context
)
{
    (void)context;

    if ((status == HAL_OK) &&
        (data != NULL) &&
        (length >= APP_FW_VERSION_RESPONSE_SIZE))
    {
        memcpy(fwVerResponse, data, APP_FW_VERSION_RESPONSE_SIZE);

        fwVerResponseLength = length;
        fwVerReadStatus = HAL_OK;
    }
    else
    {
        fwVerResponseLength = 0U;

        fwVerReadStatus = (status == HAL_OK) ?
                          HAL_ERROR : status;
    }

    fwVerReadDone = 1U;
}

/* Chemistry ID Read callback */

void BQ_ChemIDCallback(
    HAL_StatusTypeDef status,
    const uint8_t *data,
    uint16_t length,
    void *context
)
{
    (void)context;

    if ((status == HAL_OK) &&
        (data != NULL) &&
        (length >= APP_CHEM_RESPONSE_SIZE))
    {
        memcpy(chemResponse, data, APP_CHEM_RESPONSE_SIZE);

        chemResponseLength = length;
        chemReadStatus = HAL_OK;
    }
    else
    {
        chemResponseLength = 0U;

        chemReadStatus = (status == HAL_OK) ?
                         HAL_ERROR : status;
    }

    chemReadDone = 1U;
}

