/*
 * battery_profiles.c
 *
 *  Created on: 17-Dec-2026
 *      Author: Arvind
 */


#include "battery_profiles.h"

#include <stdio.h>

/*
 * Add only validated cell profiles here.
 *
 * Do not use generic chemistry values as a substitute
 * for manufacturer specifications and qualified ChemID.
 */

static const BatteryCellProfile_t s_batteryProfiles[] =
{
    {
        .profileId = BATTERY_PROFILE_ID_NONE
    }
};

#define BATTERY_PROFILE_COUNT ((uint16_t)(sizeof(s_batteryProfiles) / sizeof(s_batteryProfiles[0]) - 1U))


const BatteryCellProfile_t *BatteryProfiles_GetById(BatteryProfileId_t profileId)
{
    for (uint16_t i = 0; i < BATTERY_PROFILE_COUNT; i++)
    {
        if (s_batteryProfiles[i].profileId == profileId)
        {
            return &s_batteryProfiles[i];
        }
    }

    return NULL;
}


const BatteryCellProfile_t *BatteryProfiles_GetByIndex(uint16_t index)
{
    if (index >= BATTERY_PROFILE_COUNT)
    {
        return NULL;
    }

    return &s_batteryProfiles[index];
}


uint16_t BatteryProfiles_GetCount(void)
{
    return BATTERY_PROFILE_COUNT;
}


bool BatteryProfiles_IsChemistrySupported(BatteryChemistry_t chemistry)
{
    switch (chemistry)
    {
        case BATTERY_CHEMISTRY_LI_ION:
        case BATTERY_CHEMISTRY_LIPO:
        case BATTERY_CHEMISTRY_LIFEPO4:
            return true;

        default:
            return false;
    }
}

