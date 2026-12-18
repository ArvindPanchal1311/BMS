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
#include "bq41z90_commands.h"
#include <stdint.h>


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

HAL_StatusTypeDef SVC_BQ41Z90_SBS_ReadWord(uint8_t command, SVC_BQ41Z90_Callback callback, void *context);

HAL_StatusTypeDef SVC_BQ41Z90_SBS_WriteWord(uint8_t command, uint16_t value, SVC_BQ41Z90_Callback callback, void *context);

/*----------------------------------------------------------
 * Manufacturer Access APIs
 *----------------------------------------------------------*/
HAL_StatusTypeDef SVC_BQ41Z90_MA_Command(uint16_t macCommand, SVC_BQ41Z90_Callback callback, void *context);

/*
 * Writes a 16-bit Manufacturer Access command through
 * ManufacturerBlockAccess and reads its block response.
 */
HAL_StatusTypeDef SVC_BQ41Z90_MA_ReadBlock(uint16_t macCommand, SVC_BQ41Z90_Callback callback, void *context);

/*----------------------------------------------------------
 * Data Flash APIs
 *----------------------------------------------------------*/
/*
 * Read 32 bytes from Data Flash.
 *
 * startAddress: Physical Data Flash address.
 * callback:     Called after the read transaction completes.
 *
 * Successful callback data:
 * [0..1]  Starting address (little-endian)
 * [2..33] 32 bytes of Data Flash data
 */
HAL_StatusTypeDef SVC_BQ41Z90_DF_ReadBlock(uint16_t startAddress, SVC_BQ41Z90_Callback callback, void *context);

/*
 * Write Data Flash bytes.
 *
 * startAddress: Physical Data Flash address.
 * data:         Data to write.
 * length:       Number of Data Flash data bytes (1..30
 *               with the current 32-byte driver payload).
 */
HAL_StatusTypeDef SVC_BQ41Z90_DF_WriteBlock(uint16_t startAddress, const uint8_t *data, uint8_t length,
		SVC_BQ41Z90_Callback callback, void *context);



#ifdef __cplusplus
}
#endif


#endif /* SVC_BQ41Z90_H_ */
