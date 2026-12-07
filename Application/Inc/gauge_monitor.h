/*
 * gauge_monitor.h
 *
 *  Created on: 01-Dec-2026
 *      Author: Arvind
 */

#ifndef INC_GAUGE_MONITOR_H_
#define INC_GAUGE_MONITOR_H_

#include "main.h"
#include <stdint.h>

/* Gauge monitoring configuration */

#define GAUGE_MONITOR_INTERVAL_MS       2000U
#define GAUGE_MONITOR_CELL_COUNT        4U
#define GAUGE_MAC_CELL_BASE         0x0300U

#define GAUGE_MAC_CELL_DATA_SIZE    34U

/* Gauge monitoring data */

typedef struct {
	uint8_t updateCounter;

	uint16_t temperature_dK;

	uint32_t previousVoltage_mV;

	uint32_t presentVoltage_mV;

	int32_t cc2Current_raw;

	uint32_t power_raw;

	uint32_t compensatedVoltage_mV;

	uint8_t valid;

} GaugeCellData_t;



typedef struct
{
    uint16_t packVoltage_mV;

    int16_t current_mA;

    uint16_t temperature_dK;

    uint16_t relativeSOC;

    uint16_t remainingCapacity_mAh;

    uint16_t fullChargeCapacity_mAh;

    uint16_t validMask;

} GaugeMonitorData_t;

/* Initialization and processing */

void GAUGE_MONITOR_Init(void);
void GAUGE_MONITOR_Start(void);
void GAUGE_MONITOR_Stop(void);
void GAUGE_MONITOR_Process(void);

void GAUGE_MONITOR_ProcessCells(void);
void GAUGE_MONITOR_CellStatusStart(void);
/* Get latest monitoring data */

const GaugeMonitorData_t *GAUGE_MONITOR_GetData(void);

#endif /* INC_GAUGE_MONITOR_H_ */

