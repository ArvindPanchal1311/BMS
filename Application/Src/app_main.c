/*
 * app_main.c
 *
 *  Created on: 02-Dec-2026
 *      Author: Arvind
 */

#include "app_main.h"
#include "main.h"

#include "svc_log.h"
#include "svc_cli.h"
#include "svc_bq41z90.h"

#include "drv_smbus.h"
#include "drv_uart_dma.h"

#include <stdint.h>
#include <string.h>

//device address scanning
//#define SMBUS_SCAN_START_ADDR    0x08U
//#define SMBUS_SCAN_END_ADDR      0x77U

/* Chemistry ID Application configuration */
#define APP_CHEM_RESPONSE_SIZE    4U
/* Fw Verion Application configuration */
#define APP_FW_VERSION_RESPONSE_SIZE    11U

extern SMBUS_HandleTypeDef hsmbus1;

/* Chemistry ID response */
static volatile uint8_t chemReadDone = 0U;
static volatile HAL_StatusTypeDef chemReadStatus = HAL_ERROR;
static uint8_t chemResponse[APP_CHEM_RESPONSE_SIZE];
static uint16_t chemResponseLength = 0U;
static volatile uint16_t chemID = 0U;

/* Fw Version response */
static volatile uint8_t fwVerReadDone = 0U;
static volatile HAL_StatusTypeDef fwVerReadStatus = HAL_ERROR;
static uint8_t fwVerResponse[APP_FW_VERSION_RESPONSE_SIZE];
static uint16_t fwVerResponseLength = 0U;
static volatile uint16_t fwVersion = 0U;

/* Callback declarations */

static void BQ_FWVersionCallback(HAL_StatusTypeDef status, const uint8_t *data,
		uint16_t length, void *context);

static void BQ_ChemIDCallback(HAL_StatusTypeDef status, const uint8_t *data,
		uint16_t length, void *context);

/* Application initialization */

void APP_Main_Init(void) {
	HAL_StatusTypeDef status;

	/* Initialize logger and CLI */

	SVC_Log_Init(SVC_LOG_LEVEL_DEBUG);
	SVC_CLI_Init();

	LOG_INFO("APP", "UART DMA Ready");
	LOG_INFO("APP", "Battery Charger BQ41Z90 Started");
	LOG_INFO("APP", "Type a command and press Enter");

	/* Initialize SMBus driver */

	status = DRV_SMBUS_Init(&hsmbus1);

	if (status != HAL_OK) {
		LOG_ERROR("APP", "SMBus driver initialization failed");
		return;
	}

	LOG_INFO("APP", "SMBus driver init SUCCESS\r\n");

	/* Request FW Version using Manufacturer Access */
	status = SVC_BQ41Z90_MA_ReadBlock(
	BQ41Z90_MA_CMD_FIRMWARE_VERSION, BQ_FWVersionCallback,
	NULL);

	if (status != HAL_OK) {
		LOG_ERROR("APP", "FW Version request failed to start");
	}

}

/* Application processing */

void APP_Main_Process(void)
{
	HAL_StatusTypeDef status;

	/* Existing heartbeat LED */
	HAL_GPIO_WritePin(GPIOB, GPIO_PIN_13, SET);
	HAL_Delay(500);

	HAL_GPIO_WritePin(GPIOB, GPIO_PIN_13, RESET);
	HAL_Delay(500);

	/* Process CLI */
	SVC_CLI_Process();

	//Device scanning
//    APP_SMBUS_Scan();

	/* FW VERSIOn  Processing */
	if (fwVerReadDone != 0U) {
		fwVerReadDone = 0U;

		if (fwVerReadStatus == HAL_OK) {
			fwVersion = ((uint16_t)fwVerResponse[4] << 8) |
			             (uint16_t)fwVerResponse[5];

			LOG_INFO("APP", "MA Response Length: %u", fwVerResponseLength);

//			LOG_INFO("APP", "MA DATA: %02X %02X %02X %02X", fwVerResponse[0],
//					fwVerResponse[1], fwVerResponse[2], fwVerResponse[3]);
			LOG_INFO("APP", "FW DATA: %02X %02X %02X %02X %02X %02X %02X %02X %02X %02X %02X %02X %02X",
			         fwVerResponse[0], fwVerResponse[1], fwVerResponse[2],
			         fwVerResponse[3], fwVerResponse[4], fwVerResponse[5],
			         fwVerResponse[6], fwVerResponse[7], fwVerResponse[8],
			         fwVerResponse[9], fwVerResponse[10], fwVerResponse[11],
			         fwVerResponse[12]);

			LOG_INFO("APP", "FW VERSION: 0x%04X", fwVersion);
			/* Request Chemistry ID using Manufacturer Access */
			status = SVC_BQ41Z90_MA_ReadBlock(
			BQ41Z90_MA_CMD_CHEMISTRY_ID, BQ_ChemIDCallback,
			NULL);

			if (status != HAL_OK) {
				LOG_ERROR("APP", "Chemistry ID request failed to start");
			}
		} else {
			LOG_ERROR("APP", "Chemistry ID read failed");
		}
	}

	/* CHEM ID  processing */
	if (chemReadDone != 0U) {
		chemReadDone = 0U;

		if (chemReadStatus == HAL_OK) {
			chemID = (uint16_t) chemResponse[2]
					| ((uint16_t) chemResponse[3] << 8);

			LOG_INFO("APP", "MA Response Length: %u", chemResponseLength);

			LOG_INFO("APP", "MA DATA: %02X %02X %02X %02X", chemResponse[0],
					chemResponse[1], chemResponse[2], chemResponse[3]);

			LOG_INFO("APP", "CHEM ID: 0x%04X", chemID);
		} else {
			LOG_ERROR("APP", "Chemistry ID read failed");
		}
	}

}

/* Chemistry ID Read callback */
static void BQ_FWVersionCallback(HAL_StatusTypeDef status, const uint8_t *data,
		uint16_t length, void *context)
{
	(void) context;

	if ((status == HAL_OK) && (data != NULL) && (length >= APP_FW_VERSION_RESPONSE_SIZE))
	{
	    memcpy(fwVerResponse, data, APP_FW_VERSION_RESPONSE_SIZE);
	    fwVerResponseLength = length;
	    fwVerReadStatus = HAL_OK;
	}
	else
	{
	    fwVerResponseLength = 0U;
	    fwVerReadStatus = (status == HAL_OK) ? HAL_ERROR : status;
	}

	fwVerReadDone = 1U;
}

/* FW Version Read callback */
static void BQ_ChemIDCallback(HAL_StatusTypeDef status, const uint8_t *data,
		uint16_t length, void *context)
{
	(void) context;

	if ((status == HAL_OK) && (data != NULL)
			&& (length >= APP_CHEM_RESPONSE_SIZE)) {
		memcpy(chemResponse, data, APP_CHEM_RESPONSE_SIZE);

		chemResponseLength = length;
		chemReadStatus = HAL_OK;
	} else {
		chemResponseLength = 0U;

		chemReadStatus = (status == HAL_OK) ? HAL_ERROR : status;
	}

	chemReadDone = 1U;
}

/*
 * This function can be used to scan slave address
 */
/*
 void APP_SMBUS_Scan(void)
 {
 HAL_StatusTypeDef status;
 uint8_t found = 0U;

 LOG_INFO("SMBUS", "Starting address scan...");
 HAL_Delay(100);
 for (uint8_t address = SMBUS_SCAN_START_ADDR;
 address <= SMBUS_SCAN_END_ADDR;
 address++)
 {
 status = HAL_SMBUS_IsDeviceReady(
 &hsmbus1,
 (uint16_t)(address << 1),
 2U,
 10U
 );

 if (status == HAL_OK)
 {
 LOG_INFO("SMBUS", "ACK FOUND at 7-bit address: 0x%02X",
 address);

 found++;
 }
 }
 HAL_Delay(100);
 if (found == 0U)
 {
 LOG_ERROR("SMBUS", "No device ACK found!");

 }
 else
 {
 LOG_INFO("SMBUS", "Scan completed. Devices found: %u", found);
 }
 }
 */
