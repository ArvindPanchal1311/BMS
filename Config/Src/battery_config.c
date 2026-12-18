/*
 * battery_config.c
 *
 *  Created on: 17-Dec-2026
 *      Author: Arvind
 */

#include "battery_config.h"

#include <stddef.h>

/* Current active battery configuration */
static BatteryConfig_t s_batteryConfig = {0};

/**
 * @brief Configure the battery using a validated cell profile.
 *
 * @param profileId       Selected battery profile ID.
 * @param seriesCells     Number of cells connected in series.
 * @param chargeCurrent_mA Requested charging current.
 *
 * @return BatteryConfig_Status_t
 */
BatteryConfig_Status_t BatteryConfig_Set(BatteryProfileId_t profileId, uint8_t seriesCells, uint16_t chargeCurrent_mA)
{
    const BatteryCellProfile_t *profile;

    /* Check whether profile exists */
    profile = BatteryProfiles_GetById(profileId);

    if (profile == NULL)
    {
        return BATTERY_CONFIG_ERROR_INVALID_PROFILE;
    }

    /* Validate chemistry */
    if (!BatteryProfiles_IsChemistrySupported(profile->chemistry))
    {
        return BATTERY_CONFIG_ERROR_UNSUPPORTED_CHEMISTRY;
    }

    /* Validate series cell count */
    if ((seriesCells < BATTERY_CONFIG_MIN_CELLS) || (seriesCells > BATTERY_CONFIG_MAX_CELLS))
    {
        return BATTERY_CONFIG_ERROR_INVALID_CELL_COUNT;
    }

    /* Validate charging current */
    if ((chargeCurrent_mA == 0U) || (chargeCurrent_mA > profile->maxChargeCurrent_mA))
    {
        return BATTERY_CONFIG_ERROR_INVALID_CURRENT;
    }

    /* Populate configuration */
    s_batteryConfig.profileId = profileId;
    s_batteryConfig.chemistry = profile->chemistry;

    s_batteryConfig.seriesCells = seriesCells;

    s_batteryConfig.capacity_mAh = profile->cellCapacity_mAh;
    s_batteryConfig.chargeCurrent_mA = chargeCurrent_mA;

    /* Calculate pack voltage from qualified cell values */
    s_batteryConfig.nominalPackVoltage_mV =
        (uint32_t)profile->nominalCellVoltage_mV * seriesCells;

    s_batteryConfig.maxPackVoltage_mV =
        (uint32_t)profile->maxChargeCellVoltage_mV * seriesCells;

    s_batteryConfig.minPackVoltage_mV =
        (uint32_t)profile->minDischargeCellVoltage_mV * seriesCells;

    s_batteryConfig.isValid = true;

    return BATTERY_CONFIG_OK;
}


/**
 * @brief Get the currently active battery configuration.
 *
 * @return Pointer to active configuration.
 *         NULL if configuration is not valid.
 */
const BatteryConfig_t *BatteryConfig_Get(void)
{
    if (!s_batteryConfig.isValid)
    {
        return NULL;
    }

    return &s_batteryConfig;
}


/**
 * @brief Reset active battery configuration.
 */
void BatteryConfig_Reset(void)
{
    s_batteryConfig = (BatteryConfig_t){0};
}
