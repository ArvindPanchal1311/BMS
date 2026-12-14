/*
 * gauge_monitor.c
 *
 *  Created on: 01-Dec-2026
 *      Author: Arvind
 */

#include "gauge_monitor.h"

#include "svc_bq41z90.h"
#include "svc_log.h"

#include <stdint.h>
#include <string.h>

/* Valid data flags */

#define GAUGE_VALID_PACK_VOLTAGE       (1U << 0)
#define GAUGE_VALID_CURRENT            (1U << 1)
#define GAUGE_VALID_TEMPERATURE        (1U << 2)
#define GAUGE_VALID_SOC                (1U << 3)
#define GAUGE_VALID_REMAINING_CAP      (1U << 4)
#define GAUGE_VALID_FULL_CHARGE_CAP    (1U << 5)

/* Number of parameters to read */

#define GAUGE_TOTAL_READS              6U

/* Internal monitoring data */

static GaugeMonitorData_t gaugeData;

/* Read sequence */

static const uint8_t gaugeCommands[GAUGE_TOTAL_READS] =
{
    BQ41Z90_SBS_CMD_VOLTAGE,
    BQ41Z90_SBS_CMD_CURRENT,
    BQ41Z90_SBS_CMD_TEMPERATURE,
    BQ41Z90_SBS_CMD_RELATIVE_SOC,
    BQ41Z90_SBS_CMD_REMAINING_CAP,
    BQ41Z90_SBS_CMD_FULL_CHARGE_CAP
};

/* State machine variables */

static volatile uint8_t callbackDone = 0U;
static volatile HAL_StatusTypeDef callbackStatus = HAL_ERROR;
static volatile uint16_t callbackValue = 0U;

static uint8_t readIndex = 0U;
static uint8_t requestInProgress = 0U;
static uint8_t cycleActive = 0U;

static uint32_t nextCycleTick = 0U;
static uint32_t cycleStartTick = 0U;
static volatile uint8_t monitoringEnabled = 0U;


/* Cell monitoring state */

static GaugeCellData_t cellData[GAUGE_MONITOR_CELL_COUNT];

static uint8_t cellReadIndex = 0U;
static uint8_t cellMonitorActive = 0U;
static uint8_t cellRequestInProgress = 0U;

static volatile uint8_t cellCallbackDone = 0U;
static volatile HAL_StatusTypeDef cellCallbackStatus = HAL_ERROR;
static volatile uint16_t cellCallbackLength = 0U;
static uint8_t cellResponse[BQ41Z90_GAUGE_MAC_CELL_DATA_SIZE];

/* Callback declaration */

static void GAUGE_MONITOR_ReadCallback(
    HAL_StatusTypeDef status,
    const uint8_t *data,
    uint16_t length,
    void *context
);

static void GAUGE_MONITOR_CellReadCallback(
    HAL_StatusTypeDef status,
    const uint8_t *data,
    uint16_t length,
    void *context
);

static void GAUGE_MONITOR_PrintCellData(void);

static uint32_t GAUGE_MONITOR_ReadU32LE(const uint8_t *data)
{
    return ((uint32_t)data[0]) |
           ((uint32_t)data[1] << 8) |
           ((uint32_t)data[2] << 16) |
           ((uint32_t)data[3] << 24);
}

/* Store received value */

static void GAUGE_MONITOR_StoreValue(uint8_t index, uint16_t value)
{
    switch (index)
    {
        case 0U:
            gaugeData.packVoltage_mV = value;
            gaugeData.validMask |= GAUGE_VALID_PACK_VOLTAGE;
            break;

        case 1U:
            gaugeData.current_mA = (int16_t)value;
            gaugeData.validMask |= GAUGE_VALID_CURRENT;
            break;

        case 2U:
            gaugeData.temperature_dK = value;
            gaugeData.validMask |= GAUGE_VALID_TEMPERATURE;
            break;

        case 3U:
            gaugeData.relativeSOC = value;
            gaugeData.validMask |= GAUGE_VALID_SOC;
            break;

        case 4U:
            gaugeData.remainingCapacity_mAh = value;
            gaugeData.validMask |= GAUGE_VALID_REMAINING_CAP;
            break;

        case 5U:
            gaugeData.fullChargeCapacity_mAh = value;
            gaugeData.validMask |= GAUGE_VALID_FULL_CHARGE_CAP;
            break;

        default:
            break;
    }
}


static void GAUGE_MONITOR_StoreCellData(
    uint8_t index,
    const uint8_t *data)
{
    GaugeCellData_t *cell = &cellData[index];

    /*
     * ManufacturerAccess response layout:
     * data[0..1]  : echoed MAC command (little-endian)
     * data[2..33] : 32-byte Cell(n) IVT record
     */
    cell->updateCounter = data[2];

    cell->temperature_dK =
        (uint16_t)data[4] |
        ((uint16_t)data[5] << 8);

    cell->previousVoltage_mV =
        GAUGE_MONITOR_ReadU32LE(&data[14]);

    cell->presentVoltage_mV =
        GAUGE_MONITOR_ReadU32LE(&data[18]);

    cell->cc2Current_raw =
    		(int32_t)GAUGE_MONITOR_ReadU32LE(&data[22]);

    cell->power_raw =
        GAUGE_MONITOR_ReadU32LE(&data[26]);

    cell->compensatedVoltage_mV =
        GAUGE_MONITOR_ReadU32LE(&data[30]);

    cell->valid = 1U;
}

/* Print monitoring data */

static void GAUGE_MONITOR_PrintData(void)
{
    LOG_INFO("GAUGE", "========== BATTERY MONITOR ==========");

    if (gaugeData.validMask & GAUGE_VALID_PACK_VOLTAGE)
    {
        LOG_INFO("GAUGE", "Pack Voltage       : %u mV",
                 gaugeData.packVoltage_mV);
    }

    if (gaugeData.validMask & GAUGE_VALID_CURRENT)
    {
        LOG_INFO("GAUGE", "Current            : %d mA",
                 gaugeData.current_mA);
    }

    if (gaugeData.validMask & GAUGE_VALID_TEMPERATURE)
    {
        LOG_INFO("GAUGE", "Temperature        : %u (0.1 K)",
                 gaugeData.temperature_dK);
    }

    if (gaugeData.validMask & GAUGE_VALID_SOC)
    {
        LOG_INFO("GAUGE", "Relative SOC       : %u %%",
                 gaugeData.relativeSOC);
    }

    if (gaugeData.validMask & GAUGE_VALID_REMAINING_CAP)
    {
        LOG_INFO("GAUGE", "Remaining Capacity : %u mAh",
                 gaugeData.remainingCapacity_mAh);
    }

    if (gaugeData.validMask & GAUGE_VALID_FULL_CHARGE_CAP)
    {
        LOG_INFO("GAUGE", "Full Charge Capacity: %u mAh",
                 gaugeData.fullChargeCapacity_mAh);
    }

    LOG_INFO("GAUGE", "=====================================");
}

static void GAUGE_MONITOR_PrintCellData(void)
{
    uint8_t i;

    LOG_INFO("GAUGE", "========== CELL STATUS ==========");
    LOG_INFO("GAUGE", "Configured Cells : %u",
             GAUGE_MONITOR_CELL_COUNT);

    for (i = 0U; i < GAUGE_MONITOR_CELL_COUNT; i++)
    {
        if (cellData[i].valid != 0U)
        {
            LOG_INFO("GAUGE", "Cell %u", i + 1U);

            LOG_INFO("GAUGE", "  Present Voltage : %lu mV",
                     (unsigned long)cellData[i].presentVoltage_mV);

            LOG_INFO("GAUGE", "  Previous Voltage: %lu mV",
                     (unsigned long)cellData[i].previousVoltage_mV);

            LOG_INFO("GAUGE", "  Compensated Volt: %lu mV",
                     (unsigned long)cellData[i].compensatedVoltage_mV);

            LOG_INFO("GAUGE", "  Temperature     : %u (0.1 K)",
                     cellData[i].temperature_dK);

            LOG_INFO("GAUGE", "  CC2 Current Raw : %ld",
                     (long)cellData[i].cc2Current_raw);

            LOG_INFO("GAUGE", "  Power Raw       : %lu",
                     (unsigned long)cellData[i].power_raw);
        }
        else
        {
            LOG_WARN("GAUGE", "Cell %u: Read failed", i + 1U);
        }
    }

    LOG_INFO("GAUGE", "==================================");
}

/* Initialize gauge monitoring */

void GAUGE_MONITOR_Init(void)
{
    gaugeData = (GaugeMonitorData_t){0};

    callbackDone = 0U;
    callbackStatus = HAL_ERROR;
    callbackValue = 0U;

    readIndex = 0U;
    requestInProgress = 0U;
    cycleActive = 0U;

    /* Start first monitoring cycle immediately */

    nextCycleTick = HAL_GetTick();
}

/* Gauge monitoring processing */

void GAUGE_MONITOR_Process(void)
{
	GAUGE_MONITOR_ProcessCells();

	if (monitoringEnabled == 0U)
	{
	    return;
	}
    HAL_StatusTypeDef status;

    /* Process completed SMBus transaction */

    if (callbackDone != 0U)
    {
        callbackDone = 0U;
        requestInProgress = 0U;

        if (callbackStatus == HAL_OK)
        {
            GAUGE_MONITOR_StoreValue(readIndex, callbackValue);
        }
        else
        {
            LOG_WARN("GAUGE", "Read failed for command 0x%02X",
                     gaugeCommands[readIndex]);
        }

        readIndex++;

        /* All parameters have been processed */

        if (readIndex >= GAUGE_TOTAL_READS)
        {
            GAUGE_MONITOR_PrintData();

            cycleActive = 0U;

            return;
        }
    }

    /* Start next monitoring cycle when interval expires */

    if (cycleActive == 0U)
    {
        if ((int32_t)(HAL_GetTick() - nextCycleTick) < 0)
        {
            return;
        }

        cycleActive = 1U;
        cycleStartTick = HAL_GetTick();

        readIndex = 0U;
        gaugeData.validMask = 0U;
    }

    /* Do not start another request while one is active */

    if (requestInProgress != 0U)
    {
        return;
    }

    /* Start next SBS Read Word transaction */

    status = SVC_BQ41Z90_SBS_ReadWord(
        gaugeCommands[readIndex],
        GAUGE_MONITOR_ReadCallback,
        NULL
    );

    if (status == HAL_OK)
    {
        requestInProgress = 1U;
    }
    else if (status != HAL_BUSY)
    {
        LOG_ERROR("GAUGE", "Failed to start command 0x%02X",
                  gaugeCommands[readIndex]);

        /* Skip failed request and continue with next parameter */

        readIndex++;

        if (readIndex >= GAUGE_TOTAL_READS)
        {
            GAUGE_MONITOR_PrintData();
            cycleActive = 0U;
        }
    }

    /* Schedule next cycle at 2-second intervals */

    if (cycleActive != 0U)
    {
        nextCycleTick = cycleStartTick + GAUGE_MONITOR_INTERVAL_MS;
    }
}

void GAUGE_MONITOR_ProcessCells(void)
{
    HAL_StatusTypeDef status;
    uint16_t macCommand;

    if (cellMonitorActive == 0U)
    {
        return;
    }

    /* Process completed MAC transaction */

    if (cellCallbackDone != 0U)
    {
        cellCallbackDone = 0U;
        cellRequestInProgress = 0U;

        if ((cellCallbackStatus == HAL_OK) && (cellCallbackLength == BQ41Z90_GAUGE_MAC_CELL_DATA_SIZE))
        {
            GAUGE_MONITOR_StoreCellData(
                cellReadIndex,
                cellResponse
            );

//            For debugging
//            LOG_INFO("GAUGE", "Cell %u voltage: %lu mV", cellReadIndex + 1U, (unsigned long)cellData[cellReadIndex].presentVoltage_mV);
        }
        else
        {
            LOG_ERROR("GAUGE", "Cell %u MAC read failed",
                      cellReadIndex + 1U);
        }

        cellReadIndex++;

        if (cellReadIndex >= GAUGE_MONITOR_CELL_COUNT)
        {
            cellMonitorActive = 0U;
            GAUGE_MONITOR_PrintCellData();
            return;
        }
    }

    if (cellRequestInProgress != 0U)
    {
        return;
    }

    /* Generate MAC command: 0x0300 + cell index */

    macCommand = BQ41Z90_GAUGE_MAC_IVT_DATA_BASE + cellReadIndex;

    status = SVC_BQ41Z90_MA_ReadBlock(
        macCommand,
        GAUGE_MONITOR_CellReadCallback,
        NULL
    );

    if (status == HAL_OK)
    {
        cellRequestInProgress = 1U;
    }
    else if (status != HAL_BUSY)
    {
        LOG_ERROR("GAUGE", "Failed to start Cell MAC: 0x%04X", macCommand);

        cellReadIndex++;

        if (cellReadIndex >= GAUGE_MONITOR_CELL_COUNT)
        {
            cellMonitorActive = 0U;
            GAUGE_MONITOR_PrintCellData();
        }
    }
}

void GAUGE_MONITOR_Start(void)
{
    if (monitoringEnabled == 0U)
    {
        monitoringEnabled = 1U;

        cycleActive = 0U;
        requestInProgress = 0U;
        callbackDone = 0U;

        nextCycleTick = HAL_GetTick();

        LOG_INFO("GAUGE", "Monitoring started");
    }
}

void GAUGE_MONITOR_CellStatusStart(void)
{
    if (cellMonitorActive != 0U)
    {
        LOG_WARN("GAUGE", "Cell monitoring already active");
        return;
    }

    memset(cellData, 0, sizeof(cellData));

    cellReadIndex = 0U;
    cellRequestInProgress = 0U;
    cellCallbackDone = 0U;

    cellMonitorActive = 1U;

    LOG_INFO("GAUGE", "Cell monitoring started");
}

void GAUGE_MONITOR_Stop(void)
{
    monitoringEnabled = 0U;

    LOG_INFO("GAUGE", "Monitoring stopped");
}

/* Get latest gauge data */

const GaugeMonitorData_t *GAUGE_MONITOR_GetData(void)
{
    return &gaugeData;
}



/* SMBus read callback */
static void GAUGE_MONITOR_ReadCallback( HAL_StatusTypeDef status, const uint8_t *data,  uint16_t length, void *context)
{
    (void)context;

    if ((status == HAL_OK) && (data != NULL) && (length == 2U))
    {
        callbackValue = (uint16_t)data[0] |((uint16_t)data[1] << 8);

        callbackStatus = HAL_OK;
    }
    else
    {
        callbackStatus = (status == HAL_OK) ? HAL_ERROR : status;
    }

    callbackDone = 1U;
}


static void GAUGE_MONITOR_CellReadCallback(
    HAL_StatusTypeDef status,
    const uint8_t *data,
    uint16_t length,
    void *context)
{
    (void)context;

    if ((status == HAL_OK) && (data != NULL) && (length == BQ41Z90_GAUGE_MAC_CELL_DATA_SIZE))
    {
        memcpy(cellResponse, data, BQ41Z90_GAUGE_MAC_CELL_DATA_SIZE);

        cellCallbackStatus = HAL_OK;
        cellCallbackLength = length;
    }
    else
    {
        cellCallbackStatus = (status == HAL_OK) ? HAL_ERROR : status;
        cellCallbackLength = length;
    }

    cellCallbackDone = 1U;
}
