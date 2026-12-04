/*
 * smbus.h
 *
 *  Created on: 01-Dec-2026
 *      Author: Arvind
 */

#ifndef DRV_SMBUS_H
#define DRV_SMBUS_H

#include "main.h"
#include <stdint.h>

#define DRV_SMBUS_MAX_BLOCK_SIZE    32U

typedef void (*DRV_SMBUS_Callback)(HAL_StatusTypeDef status,
		const uint8_t *data, uint16_t length, void *context);

HAL_StatusTypeDef DRV_SMBUS_Init(SMBUS_HandleTypeDef *hsmbus);

HAL_StatusTypeDef DRV_SMBUS_ReadWord(uint8_t deviceAddress, uint8_t command,
		DRV_SMBUS_Callback callback, void *context);

HAL_StatusTypeDef DRV_SMBUS_WriteWord(uint8_t deviceAddress, uint8_t command,
		uint16_t value, DRV_SMBUS_Callback callback, void *context);

HAL_StatusTypeDef DRV_SMBUS_ReadBlock(uint8_t deviceAddress, uint8_t command,
		uint8_t *data, uint8_t capacity, DRV_SMBUS_Callback callback,
		void *context);

HAL_StatusTypeDef DRV_SMBUS_WriteBlock(uint8_t deviceAddress, uint8_t command,
		const uint8_t *data, uint8_t length, DRV_SMBUS_Callback callback,
		void *context);

#endif /* DRV_SMBUS_H */
