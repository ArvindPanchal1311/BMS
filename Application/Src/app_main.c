/*
 * app_main.c
 *
 *  Created on: 02-Dec-2026
 *      Author: Arvind
 */

#include "app_main.h"
#include "main.h"

#include "manufacturer_access.h"
#include "app_commnad.h"
#include "gauge_monitor.h"

#include "svc_log.h"
#include "svc_cli.h"
#include "svc_bq41z90.h"

#include "drv_smbus.h"
#include "drv_uart_dma.h"



#include <stdint.h>

//device address scanning
//#define SMBUS_SCAN_START_ADDR    0x08U
//#define SMBUS_SCAN_END_ADDR      0x77U

extern SMBUS_HandleTypeDef hsmbus1;

/* Application initialization */

void APP_Main_Init(void)
{
    HAL_StatusTypeDef status;

    SVC_Log_Init(SVC_LOG_LEVEL_DEBUG);

    SVC_CLI_Init();

    /* Register application command handler */

    SVC_CLI_SetCommandHandler(APP_Command_Execute);

    LOG_INFO("APP", "UART DMA Ready");
    LOG_INFO("APP", "Battery Charger BQ41Z90 Started");
    LOG_INFO("APP", "Type HELP for available commands");

    /* Initialize SMBus driver */

    status = DRV_SMBUS_Init(&hsmbus1);

    if (status != HAL_OK)
    {
        LOG_ERROR("APP", "SMBus driver initialization failed");
        return;
    }

    LOG_INFO("APP", "SMBus driver init SUCCESS");

    /* Initialize gauge monitoring - not started automatically */

    GAUGE_MONITOR_Init();
}

/* Application processing */

void APP_Main_Process(void)
{
	HAL_StatusTypeDef status;

	/* Existing heartbeat LED */
//	HAL_GPIO_WritePin(GPIOB, GPIO_PIN_13, SET);
//	HAL_Delay(500);
//
//	HAL_GPIO_WritePin(GPIOB, GPIO_PIN_13, RESET);
//	HAL_Delay(500);

	/* Process CLI */
	SVC_CLI_Process();

    /* Application command processing */
    APP_Command_Process();

    /* Gauge monitoring state machine */
    GAUGE_MONITOR_Process();

	//Device scanning
//    APP_SMBUS_Scan();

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
