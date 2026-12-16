
/*
 * bq41z90_safety.c
 *
 * Created on: 10-Dec-2026
 * Author: Arvind
 */

#include "bq41z90_status.h"
#include "bq41z90_commands.h"
#include "svc_bq41z90.h"
#include "svc_log.h"

#include <string.h>

/*----------------------------------------------------------
 * Private data
 *----------------------------------------------------------*/

static BQ41Z90_StatusRawData_t statusRawData;
static BQ41Z90_StatusDecodedData_t statusDecodedData;

static volatile uint8_t monitoringActive;
static volatile uint8_t monitoringStarted;
static volatile uint8_t callbackDone;

static uint8_t currentIndex;
static uint8_t monitoringEndIndex;

/*----------------------------------------------------------
 * Status register descriptor
 *
 * dataLength excludes the 2-byte command echo.
 *----------------------------------------------------------*/

typedef struct
{
    uint16_t command;
    BQ41Z90_StatusIndex_t index;
    uint8_t dataLength;

} BQ41Z90_StatusDescriptor_t;

static const BQ41Z90_StatusDescriptor_t statusTable[] =
{
		{BQ41Z90_MA_CMD_SAFETY_ALERT, BQ41Z90_STATUS_SAFETY_ALERT, 			4U },
		{ BQ41Z90_MA_CMD_SAFETY_STATUS, BQ41Z90_STATUS_SAFETY_STATUS, 		4U },
		{ BQ41Z90_MA_CMD_PF_ALERT, BQ41Z90_STATUS_PF_ALERT, 				4U },
		{ BQ41Z90_MA_CMD_PF_STATUS, BQ41Z90_STATUS_PF_STATUS, 				4U },
		{ BQ41Z90_MA_CMD_OPERATION_STATUS, BQ41Z90_STATUS_OPERATION, 		4U },
		{ BQ41Z90_MA_CMD_CHARGING_STATUS, BQ41Z90_STATUS_CHARGING, 			5U },
		{ BQ41Z90_MA_CMD_GAUGING_STATUS, BQ41Z90_STATUS_GAUGING, 			6U },
		{ BQ41Z90_MA_CMD_MANUFACTURING_STATUS, BQ41Z90_STATUS_MANUFACTURING, 2U }
};

#define BQ41Z90_STATUS_TABLE_COUNT (sizeof(statusTable) / sizeof(statusTable[0]))

/*
 * Decode little-endian status-register data.
 *
 * Supports payload lengths from 1 to 4 bytes.
 */
static uint32_t BQ41Z90_STATUS_DecodeValue(
    const uint8_t *data,
    uint8_t length)
{
    uint32_t value = 0U;
    uint8_t i;

    if (data == NULL)
    {
        return 0U;
    }

    for (i = 0U; (i < length) && (i < 4U); i++)
    {
        value |= ((uint32_t)data[i] << (8U * i));
    }

    return value;
}

/*----------------------------------------------------------*/

static void BQ41Z90_STATUS_StoreValue(BQ41Z90_StatusIndex_t index, uint32_t value)
{
    switch (index)
    {
        case BQ41Z90_STATUS_SAFETY_ALERT:
            statusRawData.safetyAlert = value;
            break;

        case BQ41Z90_STATUS_SAFETY_STATUS:
            statusRawData.safetyStatus = value;
            statusRawData.valid = 1U;
            break;

        case BQ41Z90_STATUS_PF_ALERT:
            statusRawData.pfAlert = value;
            break;

        case BQ41Z90_STATUS_PF_STATUS:
            statusRawData.pfStatus = value;
            break;

        case BQ41Z90_STATUS_OPERATION:
            statusRawData.operationStatus = value;
            break;

        case BQ41Z90_STATUS_MANUFACTURING:
            statusRawData.manufacturingStatus = (uint16_t)value;
            break;

        default:
            break;
    }

    statusRawData.validMask |= (1UL << (uint32_t)index);
}

/*----------------------------------------------------------
 * ManufacturerBlockAccess callback
 *----------------------------------------------------------*/

static void BQ41Z90_STATUS_ReadCallback(
    HAL_StatusTypeDef status,
    const uint8_t *data,
    uint16_t length,
    void *context)
{
    uint16_t receivedCommand;
    uint32_t value;
    uint16_t expectedLength;

    (void)context;

    statusRawData.readPending = 0U;
	
	
    if (currentIndex >= BQ41Z90_STATUS_TABLE_COUNT)
    {
        callbackDone = 1U;
        return;
    }
    expectedLength = (uint16_t)(2U + statusTable[currentIndex].dataLength);

    /* Check transaction status and response length */
    if ((status != HAL_OK) || (data == NULL) || (length != expectedLength))
    {
        statusRawData.errorMask |= (1UL << currentIndex);
        callbackDone = 1U;
        return;
    }

    /*
     * ManufacturerBlockAccess response:
     *
     * data[0..1] : MAC command echo
     * data[2..N] : Status register payload
     *
     * Command echo is little-endian.
     */

    /*Temporary for debugging*/
//    LOG_INFO("safety", "Charging Status raw bytes:");
//
//    for (uint8_t i = 0; i < length; i++)
//    {
//        LOG_INFO("safety","Byte[%u] = 0x%02X", i, data[i]);
//    }

    receivedCommand = (uint16_t)data[0] | ((uint16_t)data[1] << 8U);

    if (receivedCommand != statusTable[currentIndex].command)
    {
        statusRawData.errorMask |= (1UL << currentIndex);
        callbackDone = 1U;
        return;
    }

    /* Preserve complete Charging/Gauging responses. Their payloads exceed
     * the 4-byte limit of the generic status-value decoder.
     */
    if (statusTable[currentIndex].index == BQ41Z90_STATUS_CHARGING)
    {
        memcpy(statusRawData.chargingResponse, data,
               sizeof(statusRawData.chargingResponse));
        statusRawData.validMask |= BQ41Z90_STATUS_VALID_CHARGING;
    }
    else if (statusTable[currentIndex].index == BQ41Z90_STATUS_GAUGING)
    {
        memcpy(statusRawData.gaugingResponse, data,
               sizeof(statusRawData.gaugingResponse));
        statusRawData.validMask |= BQ41Z90_STATUS_VALID_GAUGING;
    }
    else
    {
        /* Decode payload after the 2-byte command echo. */
        value = BQ41Z90_STATUS_DecodeValue(
            &data[2],
            statusTable[currentIndex].dataLength
        );

        BQ41Z90_STATUS_StoreValue(
            statusTable[currentIndex].index,
            value
        );
    }

    callbackDone = 1U;
}

/*----------------------------------------------------------
 * Start one status-register request
 *----------------------------------------------------------*/

static HAL_StatusTypeDef BQ41Z90_STATUS_StartRequest(void)
{
    HAL_StatusTypeDef status;

    if (statusRawData.readPending != 0U)
    {
        return HAL_BUSY;
    }

    if (currentIndex >= BQ41Z90_STATUS_TABLE_COUNT)
    {
        return HAL_ERROR;
    }

    statusRawData.readPending = 1U;

    status = SVC_BQ41Z90_MA_ReadBlock(
        statusTable[currentIndex].command,
        BQ41Z90_STATUS_ReadCallback,
        NULL
    );

    /* No callback is expected if the service rejects the request. */
    if (status != HAL_OK)
    {
        statusRawData.readPending = 0U;
    }

    return status;
}

/*----------------------------------------------------------
 * Start monitoring from selected register index
 *----------------------------------------------------------*/

static HAL_StatusTypeDef BQ41Z90_STATUS_StartScan(
    uint8_t startIndex,
    uint8_t endIndex)
{
    if ((monitoringActive != 0U) ||
        (statusRawData.readPending != 0U))
    {
        return HAL_BUSY;
    }

    if ((startIndex >= BQ41Z90_STATUS_TABLE_COUNT) ||
        (endIndex > BQ41Z90_STATUS_TABLE_COUNT) ||
        (startIndex >= endIndex))
    {
        return HAL_ERROR;
    }

    memset(&statusRawData, 0, sizeof(statusRawData));
    memset(&statusDecodedData, 0, sizeof(statusDecodedData));

    currentIndex = startIndex;
    monitoringEndIndex = endIndex;

    callbackDone = 0U;
    monitoringStarted = 1U;
    monitoringActive = 1U;

    return HAL_OK;
}

/*----------------------------------------------------------
 * Finalize current scan and refresh decoded data.
 *----------------------------------------------------------*/
static void BQ41Z90_STATUS_FinalizeScan(void)
{
    BQ41Z90_STATUS_Decode(&statusRawData, &statusDecodedData);
    monitoringActive = 0U;
}

/*----------------------------------------------------------
 * Public APIs
 *----------------------------------------------------------*/

void BQ41Z90_STATUS_Init(void)
{
    memset(&statusRawData, 0, sizeof(statusRawData));
    memset(&statusDecodedData, 0, sizeof(statusDecodedData));

    monitoringActive = 0U;
    monitoringStarted = 0U;
    callbackDone = 0U;

    currentIndex = 0U;
    monitoringEndIndex = 0U;
}

/*----------------------------------------------------------*/

/*
 * Read only Safety Status.
 *
 * Safety Status is register index 1.
 */
HAL_StatusTypeDef BQ41Z90_STATUS_ReadSafetyStatus(void)
{
    return BQ41Z90_STATUS_StartScan(BQ41Z90_STATUS_SAFETY_STATUS,
                                    BQ41Z90_STATUS_SAFETY_STATUS + 1U);
}

HAL_StatusTypeDef BQ41Z90_SAFETY_ReadStatus(void)
{
    return BQ41Z90_STATUS_ReadSafetyStatus();
}

/*----------------------------------------------------------*/

/*
 * Start complete status-register scan.
 *
 * Reads all eight registers sequentially.
 */
HAL_StatusTypeDef BQ41Z90_STATUS_StartMonitoring(void)
{
    return BQ41Z90_STATUS_StartScan(0U, BQ41Z90_STATUS_TABLE_COUNT);
}

/*----------------------------------------------------------*/

void BQ41Z90_STATUS_Process(void)
{
    HAL_StatusTypeDef status;

    if (monitoringActive == 0U)
    {
        return;
    }

    /* Wait for current asynchronous transaction */
    if (statusRawData.readPending != 0U)
    {
        return;
    }

    /* Process completed transaction */
    if (callbackDone != 0U)
    {
        callbackDone = 0U;

        currentIndex++;

        if (currentIndex >= monitoringEndIndex)
        {
            BQ41Z90_STATUS_FinalizeScan();	//fill the bits of each register
            return;
        }
    }

    /* Start next status-register request */
    status = BQ41Z90_STATUS_StartRequest();

    if (status == HAL_BUSY)
    {
        /* Retry on next Process() call */
        return;
    }

    if (status != HAL_OK)
    {
        statusRawData.errorMask |= (1UL << currentIndex);

        currentIndex++;

        if (currentIndex >= monitoringEndIndex)
        {
            BQ41Z90_STATUS_FinalizeScan();	//fill the bits of each register
        }
    }
}

/*----------------------------------------------------------*/

const BQ41Z90_StatusRawData_t *BQ41Z90_STATUS_GetData(void)
{
	return &statusRawData;
}

const BQ41Z90_StatusDecodedData_t *BQ41Z90_STATUS_GetDecodedData(void)
{
    return &statusDecodedData;
}

/*----------------------------------------------------------*/

/*
 * Returns:
 * 1 = Safety fault active OR Safety Status unavailable/error
 * 0 = Safety Status successfully read and no fault bits set
 */
uint8_t BQ41Z90_STATUS_IsSafetyFaultActive(void)
{
    if (statusRawData.valid == 0U)
    {
        return 1U;
    }

    if ((statusRawData.validMask & BQ41Z90_STATUS_VALID_SAFETY_STATUS) == 0U)
    {
        return 1U;
    }

    if ((statusRawData.errorMask & BQ41Z90_STATUS_VALID_SAFETY_STATUS) != 0U)
    {
        return 1U;
    }

    return (statusRawData.safetyStatus != 0U) ? 1U : 0U;
}

/*----------------------------------------------------------*/

uint8_t BQ41Z90_STATUS_IsMonitoringComplete(void)
{
    return ((monitoringStarted != 0U) && (monitoringActive == 0U)) ? 1U : 0U;
}


void BQ41Z90_STATUS_Decode(BQ41Z90_StatusRawData_t *rawData, BQ41Z90_StatusDecodedData_t *decodedData)
{
    if ((rawData == NULL) || (decodedData == NULL))
    {
        return;
    }

    /* Clear previous scan results so failed/invalid registers cannot leave
     * stale decoded flags from an earlier scan.
     */
    memset(decodedData, 0, sizeof(*decodedData));

    if ((rawData->validMask & BQ41Z90_STATUS_VALID_SAFETY_ALERT) != 0U)
    {
        BQ41Z90_DecodeSafetyAlert(rawData->safetyAlert, &decodedData->safetyAlertFlags);
    }

    if ((rawData->validMask & BQ41Z90_STATUS_VALID_SAFETY_STATUS) != 0U)
    {
        BQ41Z90_DecodeSafetyStatus(rawData->safetyStatus, &decodedData->safetyStatusFlags);
    }

    if ((rawData->validMask & BQ41Z90_STATUS_VALID_PF_ALERT) != 0U)
    {
        BQ41Z90_DecodePFAlert(rawData->pfAlert, &decodedData->pfAlertFlags);
    }

    if ((rawData->validMask & BQ41Z90_STATUS_VALID_PF_STATUS) != 0U)
    {
        BQ41Z90_DecodePFStatus(rawData->pfStatus, &decodedData->pfStatusFlags);
    }

    if ((rawData->validMask & BQ41Z90_STATUS_VALID_OPERATION) != 0U)
    {
        BQ41Z90_DecodeOperationStatus(rawData->operationStatus, &decodedData->operationStatusFlags);
    }

    if ((rawData->validMask & BQ41Z90_STATUS_VALID_CHARGING) != 0U)
    {
        (void)BQ41Z90_DecodeChargingResponse(rawData->chargingResponse, sizeof(rawData->chargingResponse), &decodedData->chargingData);
    }

    if ((rawData->validMask & BQ41Z90_STATUS_VALID_GAUGING) != 0U)
    {
        (void)BQ41Z90_DecodeGaugingResponse(rawData->gaugingResponse, sizeof(rawData->gaugingResponse), &decodedData->gaugingData);
    }

    if ((rawData->validMask & BQ41Z90_STATUS_VALID_MANUFACTURING) != 0U)
    {
        BQ41Z90_DecodeManufacturingStatus(rawData->manufacturingStatus, &decodedData->manufacturingFlags);
    }
}
