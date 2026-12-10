/*
 * bq41z90.h
 *
 *  Created on: 01-Dec-2026
 *      Author: Arvind
 */

#ifndef SVC_BQ41Z90_H_
#define SVC_BQ41Z90_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "drv_smbus.h"
#include <stdint.h>

/*----------------------------------------------------------
 * Device configuration
 *----------------------------------------------------------*/

#define BQ41Z90_I2C_ADDRESS              0x0BU

/*----------------------------------------------------------
 * SBS command definitions
 *----------------------------------------------------------*/

#define BQ41Z90_SBS_CMD_TEMPERATURE	     0x08U
#define BQ41Z90_SBS_CMD_VOLTAGE          0x09U
#define BQ41Z90_SBS_CMD_CURRENT          0x0AU
#define BQ41Z90_SBS_CMD_RELATIVE_SOC     0x0DU
#define BQ41Z90_SBS_CMD_REMAINING_CAP    0x0FU
#define BQ41Z90_SBS_CMD_FULL_CHARGE_CAP  0x10U
#define BQ41Z90_SBS_CMD_BATTERY_STATUS   0x16U

/*----------------------------------------------------------
 * Manufacturer Access command definitions
 *----------------------------------------------------------*/

#define BQ41Z90_MA_CMD_FIRMWARE_VERSION  0x0002U
#define BQ41Z90_MA_CMD_CHEMISTRY_ID      0x0006U

#define BQ41Z90_MA_BLOCK_ACCESS          0x44U

#define BQ41Z90_MA_MAX_RESPONSE_SIZE     34U

/*----------------------------------------------------------
 * Callback
 *----------------------------------------------------------*/

typedef void (*SVC_BQ41Z90_Callback)(
    HAL_StatusTypeDef status,
    const uint8_t *data,
    uint16_t length,
    void *context
);


/* SMBUS INIT*/
HAL_StatusTypeDef SVC_SMBUS_Init(SMBUS_HandleTypeDef *hsmbus);

/*----------------------------------------------------------
 * SBS APIs
 *----------------------------------------------------------*/

HAL_StatusTypeDef SVC_BQ41Z90_SBS_ReadWord(
    uint8_t command,
    SVC_BQ41Z90_Callback callback,
    void *context
);

HAL_StatusTypeDef SVC_BQ41Z90_SBS_WriteWord(
    uint8_t command,
    uint16_t value,
    SVC_BQ41Z90_Callback callback,
    void *context
);

/*----------------------------------------------------------
 * Manufacturer Access APIs
 *----------------------------------------------------------*/

/*
 * Writes a 16-bit Manufacturer Access command through
 * ManufacturerBlockAccess and reads its block response.
 */
HAL_StatusTypeDef SVC_BQ41Z90_MA_ReadBlock(
    uint16_t macCommand,
    SVC_BQ41Z90_Callback callback,
    void *context
);

#ifdef __cplusplus
}
#endif


#endif /* SVC_BQ41Z90_H_ */
