/*
 * battery_profiles.h
 *
 *  Created on: 17-Dec-2026
 *      Author: Arvind
 */

#ifndef INC_BATTERY_PROFILES_H_
#define INC_BATTERY_PROFILES_H_


#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include <stdbool.h>

/* Supported battery chemistry types */
typedef enum
{
    BATTERY_CHEMISTRY_NONE = 0,
    BATTERY_CHEMISTRY_LI_ION,
    BATTERY_CHEMISTRY_LIPO,
    BATTERY_CHEMISTRY_LIFEPO4

} BatteryChemistry_t;


/* Unique ID for each qualified cell profile */
typedef enum
{
    BATTERY_PROFILE_ID_NONE = 0

    /* Add validated cell profile IDs here */

} BatteryProfileId_t;


/* Cell-specific battery profile */
typedef struct
{
    BatteryProfileId_t  profileId;
    const char         *cellModel;
    BatteryChemistry_t  chemistry;

    uint16_t chemID;

    uint16_t nominalCellVoltage_mV;
    uint16_t maxChargeCellVoltage_mV;
    uint16_t minDischargeCellVoltage_mV;

    uint16_t cellCapacity_mAh;
    uint16_t maxChargeCurrent_mA;

} BatteryCellProfile_t;


/* Profile management APIs */
const BatteryCellProfile_t *BatteryProfiles_GetById( BatteryProfileId_t profileId);

const BatteryCellProfile_t *BatteryProfiles_GetByIndex(uint16_t index);

uint16_t BatteryProfiles_GetCount(void);

bool BatteryProfiles_IsChemistrySupported(BatteryChemistry_t chemistry);


#ifdef __cplusplus
}
#endif


#endif /* INC_BATTERY_PROFILES_H_ */
