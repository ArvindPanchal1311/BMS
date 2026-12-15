
/*
 * bq41z90_safety.c
 *
 * Created on: 10-Dec-2026
 * Author: Arvind
 */

#include "bq41z90_safety.h"
#include "bq41z90_commands.h"
#include "svc_bq41z90.h"
#include "svc_log.h"

#include <string.h>

/*----------------------------------------------------------
 * Private data
 *----------------------------------------------------------*/

static BQ41Z90_SafetyData_t safetyData;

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
static uint32_t BQ41Z90_SAFETY_DecodeValue(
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

static void BQ41Z90_SAFETY_StoreValue(
    BQ41Z90_StatusIndex_t index,
    uint32_t value)
{
    switch (index)
    {
        case BQ41Z90_STATUS_SAFETY_ALERT:
            safetyData.safetyAlert = value;
            break;

        case BQ41Z90_STATUS_SAFETY_STATUS:
            safetyData.safetyStatus = value;
            safetyData.valid = 1U;
            break;

        case BQ41Z90_STATUS_PF_ALERT:
            safetyData.pfAlert = value;
            break;

        case BQ41Z90_STATUS_PF_STATUS:
            safetyData.pfStatus = value;
            break;

        case BQ41Z90_STATUS_OPERATION:
            safetyData.operationStatus = value;
            break;

        case BQ41Z90_STATUS_CHARGING:
            safetyData.chargingStatus = value;
            break;

        case BQ41Z90_STATUS_GAUGING:
            safetyData.gaugingStatus = value;
            break;

        case BQ41Z90_STATUS_MANUFACTURING:
            safetyData.manufacturingStatus = (uint16_t)value;
            break;

        default:
            break;
    }

    safetyData.validMask |= (1UL << (uint32_t)index);
}

/*----------------------------------------------------------
 * ManufacturerBlockAccess callback
 *----------------------------------------------------------*/

static void BQ41Z90_SAFETY_ReadCallback(
    HAL_StatusTypeDef status,
    const uint8_t *data,
    uint16_t length,
    void *context)
{
    uint16_t receivedCommand;
    uint32_t value;
    uint16_t expectedLength;

    (void)context;

    safetyData.readPending = 0U;
	
	
    if (currentIndex >= BQ41Z90_STATUS_TABLE_COUNT)
    {
        callbackDone = 1U;
        return;
    }
    expectedLength = (uint16_t)(2U + statusTable[currentIndex].dataLength);

    /* Check transaction status and response length */
    if ((status != HAL_OK) || (data == NULL) || (length != expectedLength))
    {
        safetyData.errorMask |= (1UL << currentIndex);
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
        safetyData.errorMask |= (1UL << currentIndex);
        callbackDone = 1U;
        return;
    }

    /* Decode payload after the 2-byte command echo */
    value = BQ41Z90_SAFETY_DecodeValue(
        &data[2],
        statusTable[currentIndex].dataLength
    );

    BQ41Z90_SAFETY_StoreValue(
        statusTable[currentIndex].index,
        value
    );

    callbackDone = 1U;
}

/*----------------------------------------------------------
 * Start one status-register request
 *----------------------------------------------------------*/

static HAL_StatusTypeDef BQ41Z90_SAFETY_StartRequest(void)
{
    HAL_StatusTypeDef status;

    if (safetyData.readPending != 0U)
    {
        return HAL_BUSY;
    }

    if (currentIndex >= BQ41Z90_STATUS_TABLE_COUNT)
    {
        return HAL_ERROR;
    }

    safetyData.readPending = 1U;

    status = SVC_BQ41Z90_MA_ReadBlock(
        statusTable[currentIndex].command,
        BQ41Z90_SAFETY_ReadCallback,
        NULL
    );

    /* No callback is expected if the service rejects the request. */
    if (status != HAL_OK)
    {
        safetyData.readPending = 0U;
    }

    return status;
}

/*----------------------------------------------------------
 * Start monitoring from selected register index
 *----------------------------------------------------------*/

static HAL_StatusTypeDef BQ41Z90_SAFETY_StartScan(
    uint8_t startIndex,
    uint8_t endIndex)
{
    if ((monitoringActive != 0U) ||
        (safetyData.readPending != 0U))
    {
        return HAL_BUSY;
    }

    if ((startIndex >= BQ41Z90_STATUS_TABLE_COUNT) ||
        (endIndex > BQ41Z90_STATUS_TABLE_COUNT) ||
        (startIndex >= endIndex))
    {
        return HAL_ERROR;
    }

    memset(&safetyData, 0, sizeof(safetyData));

    currentIndex = startIndex;
    monitoringEndIndex = endIndex;

    callbackDone = 0U;
    monitoringStarted = 1U;
    monitoringActive = 1U;

    return HAL_OK;
}

/*----------------------------------------------------------
 * Public APIs
 *----------------------------------------------------------*/

void BQ41Z90_SAFETY_Init(void)
{
    memset(&safetyData, 0, sizeof(safetyData));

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
HAL_StatusTypeDef BQ41Z90_SAFETY_ReadStatus(void)
{
    return BQ41Z90_SAFETY_StartScan( BQ41Z90_STATUS_SAFETY_STATUS,BQ41Z90_STATUS_SAFETY_STATUS + 1U);
}

/*----------------------------------------------------------*/

/*
 * Start complete status-register scan.
 *
 * Reads all eight registers sequentially.
 */
HAL_StatusTypeDef BQ41Z90_SAFETY_StartMonitoring(void)
{
    return BQ41Z90_SAFETY_StartScan(0U, BQ41Z90_STATUS_TABLE_COUNT);
}

/*----------------------------------------------------------*/

void BQ41Z90_SAFETY_Process(void)
{
    HAL_StatusTypeDef status;

    if (monitoringActive == 0U)
    {
        return;
    }

    /* Wait for current asynchronous transaction */
    if (safetyData.readPending != 0U)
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
            monitoringActive = 0U;
            return;
        }
    }

    /* Start next status-register request */
    status = BQ41Z90_SAFETY_StartRequest();

    if (status == HAL_BUSY)
    {
        /* Retry on next Process() call */
        return;
    }

    if (status != HAL_OK)
    {
        safetyData.errorMask |= (1UL << currentIndex);

        currentIndex++;

        if (currentIndex >= monitoringEndIndex)
        {
            monitoringActive = 0U;
        }
    }
}

/*----------------------------------------------------------*/

const BQ41Z90_SafetyData_t *BQ41Z90_SAFETY_GetData(void)
{
	return &safetyData;
}

/*----------------------------------------------------------*/

/*
 * Returns:
 * 1 = Safety fault active OR Safety Status unavailable/error
 * 0 = Safety Status successfully read and no fault bits set
 */
uint8_t BQ41Z90_SAFETY_IsFaultActive(void)
{
    if (safetyData.valid == 0U)
    {
        return 1U;
    }

    if ((safetyData.validMask & BQ41Z90_STATUS_VALID_SAFETY_STATUS) == 0U)
    {
        return 1U;
    }

    if ((safetyData.errorMask & BQ41Z90_STATUS_VALID_SAFETY_STATUS) != 0U)
    {
        return 1U;
    }

    return (safetyData.safetyStatus != 0U) ? 1U : 0U;
}

/*----------------------------------------------------------*/

uint8_t BQ41Z90_SAFETY_IsMonitoringComplete(void)
{
    return ((monitoringStarted != 0U) && (monitoringActive == 0U)) ? 1U : 0U;
}
