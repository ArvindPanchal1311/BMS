/*
 * battery_config.h
 *
 *  Created on: 17-Dec-2026
 *      Author: Arvind
 */

#ifndef INC_BATTERY_CONFIG_H_
#define INC_BATTERY_CONFIG_H_


#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include <stdbool.h>

#include "battery_profiles.h"

/* Supported series cell range of BQ41Z90 */
#define BATTERY_CONFIG_MIN_CELLS       3U
#define BATTERY_CONFIG_MAX_CELLS       16U


/* Battery configuration error codes */
typedef enum
{
    BATTERY_CONFIG_OK = 0,
    BATTERY_CONFIG_ERROR_INVALID_PROFILE,
    BATTERY_CONFIG_ERROR_INVALID_CELL_COUNT,
    BATTERY_CONFIG_ERROR_INVALID_CURRENT,
    BATTERY_CONFIG_ERROR_UNSUPPORTED_CHEMISTRY

} BatteryConfig_Status_t;


/* Application battery configuration */
typedef struct
{
    BatteryProfileId_t profileId;

    BatteryChemistry_t chemistry;

    uint8_t seriesCells;

    uint16_t capacity_mAh;
    uint16_t chargeCurrent_mA;

    uint32_t nominalPackVoltage_mV;
    uint32_t maxPackVoltage_mV;
    uint32_t minPackVoltage_mV;

    bool isValid;

} BatteryConfig_t;


/* Battery configuration APIs */

BatteryConfig_Status_t BatteryConfig_Set(BatteryProfileId_t profileId, uint8_t seriesCells, uint16_t chargeCurrent_mA);

const BatteryConfig_t *BatteryConfig_Get(void);

void BatteryConfig_Reset(void);


#ifdef __cplusplus
}
#endif


#endif /* INC_BATTERY_CONFIG_H_ */
