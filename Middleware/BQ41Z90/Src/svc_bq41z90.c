/*
 * bq41z90.c
 *
 *  Created on: 01-Dec-2026
 *      Author: Arvind
 */


#include "svc_bq41z90.h"
#include <string.h>

/*----------------------------------------------------------
 * Private context
 *----------------------------------------------------------*/

typedef struct
{
    uint8_t busy;

    uint8_t responseBuffer[BQ41Z90_MA_MAX_RESPONSE_SIZE];

    SVC_BQ41Z90_Callback callback;
    void *callbackContext;

} SVC_BQ41Z90_Context_t;

static SVC_BQ41Z90_Context_t bq41z90;

/*----------------------------------------------------------
 * Private functions
 *----------------------------------------------------------*/

static void SVC_BQ41Z90_MA_WriteCallback(
    HAL_StatusTypeDef status,
    const uint8_t *data,
    uint16_t length,
    void *context
);

static void SVC_BQ41Z90_MA_ReadCallback(
    HAL_StatusTypeDef status,
    const uint8_t *data,
    uint16_t length,
    void *context
);

/* SMBUS INIT*/
HAL_StatusTypeDef SVC_SMBUS_Init(SMBUS_HandleTypeDef *hsmbus){
	return  (DRV_SMBUS_Init(hsmbus) == HAL_OK)? HAL_OK : HAL_ERROR;
}

static void SVC_BQ41Z90_MA_Complete(
    HAL_StatusTypeDef status,
    const uint8_t *data,
    uint16_t length
)
{
    SVC_BQ41Z90_Callback callback = bq41z90.callback;
    void *context = bq41z90.callbackContext;

    /* Release service before calling application callback */
    bq41z90.busy = 0U;
    bq41z90.callback = NULL;
    bq41z90.callbackContext = NULL;

    if (callback != NULL)
    {
        callback(status, data, length, context);
    }
}

/*----------------------------------------------------------
 * SBS - Read Word
 *----------------------------------------------------------*/

HAL_StatusTypeDef SVC_BQ41Z90_SBS_ReadWord(
    uint8_t command,
    SVC_BQ41Z90_Callback callback,
    void *context
)
{
    return DRV_SMBUS_ReadWord(
        BQ41Z90_I2C_ADDRESS,
        command,
        callback,
        context
    );
}

/*----------------------------------------------------------
 * SBS - Write Word
 *----------------------------------------------------------*/

HAL_StatusTypeDef SVC_BQ41Z90_SBS_WriteWord(
    uint8_t command,
    uint16_t value,
    SVC_BQ41Z90_Callback callback,
    void *context
)
{
    return DRV_SMBUS_WriteWord(
        BQ41Z90_I2C_ADDRESS,
        command,
        value,
        callback,
        context
    );
}

/*----------------------------------------------------------
 * Manufacturer Access - Read Block
 *----------------------------------------------------------*/

HAL_StatusTypeDef SVC_BQ41Z90_MA_Command(uint16_t macCommand, SVC_BQ41Z90_Callback callback, void *context)
{
	return DRV_SMBUS_WriteWord(BQ41Z90_I2C_ADDRESS,BQ41Z90_SBS_CMD_MANUFACTURER_ACCESS, macCommand, callback, context);
}

HAL_StatusTypeDef SVC_BQ41Z90_MA_ReadBlock(
    uint16_t macCommand,
    SVC_BQ41Z90_Callback callback,
    void *context
)
{
    HAL_StatusTypeDef status;
    uint8_t commandData[2];

    if (bq41z90.busy != 0U)
    {
        return HAL_BUSY;
    }

    if (callback == NULL)
    {
        return HAL_ERROR;
    }

    /* Manufacturer Access command is little-endian */
    commandData[0] = (uint8_t)(macCommand & 0xFFU);
    commandData[1] = (uint8_t)((macCommand >> 8) & 0xFFU);

    bq41z90.busy = 1U;
    bq41z90.callback = callback;
    bq41z90.callbackContext = context;

    /*
     * Step 1:
     * Write MAC command through ManufacturerBlockAccess (0x44).
     */
    status = DRV_SMBUS_WriteBlock(
        BQ41Z90_I2C_ADDRESS,
		BQ41Z90_SBS_CMD_MANUFACTURER_BLOCK,
        commandData,
        sizeof(commandData),
        SVC_BQ41Z90_MA_WriteCallback,
        NULL
    );

    if (status != HAL_OK)
    {
        bq41z90.busy = 0U;
        bq41z90.callback = NULL;
        bq41z90.callbackContext = NULL;
    }

    return status;
}

/*----------------------------------------------------------
 * Manufacturer Access - Write Complete Callback
 *----------------------------------------------------------*/

static void SVC_BQ41Z90_MA_WriteCallback(
    HAL_StatusTypeDef status,
    const uint8_t *data,
    uint16_t length,
    void *context
)
{
    HAL_StatusTypeDef nextStatus;

    (void)data;
    (void)length;
    (void)context;

    if (status != HAL_OK)
    {
        SVC_BQ41Z90_MA_Complete(status, NULL, 0U);
        return;
    }

    /*
     * Step 2:
     * Read the response from ManufacturerBlockAccess (0x44).
     */
    nextStatus = DRV_SMBUS_ReadBlock(
        BQ41Z90_I2C_ADDRESS,
		BQ41Z90_SBS_CMD_MANUFACTURER_BLOCK,
        bq41z90.responseBuffer,
        BQ41Z90_MA_MAX_RESPONSE_SIZE,
        SVC_BQ41Z90_MA_ReadCallback,
        NULL
    );

    if (nextStatus != HAL_OK)
    {
        SVC_BQ41Z90_MA_Complete(nextStatus, NULL, 0U);
    }
}

/*----------------------------------------------------------
 * Manufacturer Access - Read Complete Callback
 *----------------------------------------------------------*/

static void SVC_BQ41Z90_MA_ReadCallback(
    HAL_StatusTypeDef status,
    const uint8_t *data,
    uint16_t length,
    void *context
)
{
    (void)context;

    if ((status == HAL_OK) && (data != NULL))
    {
        SVC_BQ41Z90_MA_Complete(
            HAL_OK,
            data,
            length
        );
    }
    else
    {
        SVC_BQ41Z90_MA_Complete(
            (status == HAL_OK) ? HAL_ERROR : status,
            NULL,
            0U
        );
    }
}
