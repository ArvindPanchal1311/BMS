/*
 * app_main.c
 *
 *  Created on: 02-Dec-2026
 *      Author: Arvind
 */

#include <bq41z90_Status.h>
#include "app_main.h"
#include "main.h"

#include "manufacturer_access.h"
#include "app_commnad.h"
#include "gauge_monitor.h"

#include "svc_log.h"
#include "svc_cli.h"
#include "svc_bq41z90.h"
#include <stdint.h>

#define BQ_STATUS_REFRESH_INTERVAL_MS    2000U

static uint8_t StatusReportPrinted = 0U;
static uint32_t lastStatusScanTick = 0U;
static uint32_t heartbeatTick = 0U;

extern SMBUS_HandleTypeDef hsmbus1;

//for testing purpose of DF read/write DATA flash
#define BQ_DF_TEST_ADDRESS    0x4000U
#define BQ_DF_DESIGCAP_ADDRESS    0x40FEU
static void BQ_DataFlashReadTest(void);
static void BQ_DataFlashReadCallback(HAL_StatusTypeDef status, const uint8_t *data, uint16_t length, void *context);
/* Application initialization */

void APP_Main_Init(void)
{
    HAL_StatusTypeDef status;

    SVC_Log_Init(SVC_LOG_LEVEL_DEBUG);
    SVC_CLI_Init();

    SVC_CLI_SetCommandHandler(APP_Command_Execute);

    LOG_INFO("APP", "UART DMA Ready");
    LOG_INFO("APP", "Battery Charger BQ41Z90 Started");
    LOG_INFO("APP", "Type HELP for available commands");

    status = SVC_SMBUS_Init(&hsmbus1);

    if (status != HAL_OK)
    {
        LOG_ERROR("APP", "SMBus driver initialization failed");
        return;
    }

    LOG_INFO("APP", "SMBus driver init SUCCESS");

    BQ41Z90_STATUS_Init();

    BQ_DataFlashReadTest();
//    GAUGE_MONITOR_Init();
//
//    StatusReportPrinted = 0U;
//    lastStatusScanTick = HAL_GetTick();
//
//    if (BQ41Z90_STATUS_StartMonitoring() == HAL_OK)
//    {
//        LOG_INFO("BQ", "Initial rawStatus scan started");
//    }
}

/* Application processing */

void APP_Main_Process(void)
{
    const BQ41Z90_StatusRawData_t *rawData;
//    const BQ41Z90_StatusDecodedData_t * decodedData;
    uint32_t currentTick;

    currentTick = HAL_GetTick();

    /* Non-blocking heartbeat LED */
    if ((currentTick - heartbeatTick) >= 500U)
    {
        heartbeatTick = currentTick;

        HAL_GPIO_TogglePin(GPIOB, GPIO_PIN_13);
    }

    /* Process CLI */
    SVC_CLI_Process();

    /* Process application commands */
    APP_Command_Process();

    /* Process safety monitoring state machine */
    BQ41Z90_STATUS_Process();

    /*
     * Do not run GAUGE_MONITOR_Process() simultaneously
     * until SMBus transaction arbitration is implemented.
     */
//    GAUGE_MONITOR_Process();

    /* Print once after scan completion */
    if ((BQ41Z90_STATUS_IsMonitoringComplete() != 0U) && (StatusReportPrinted == 0U))
    {
    	rawData = BQ41Z90_STATUS_GetData();
//    	decodedData = BQ41Z90_STATUS_GetDecodedData();

        LOG_INFO("BQ", "--------------------------------");

        LOG_INFO("BQ", "Safety Alert        : 0x%08lX",
                 (unsigned long)rawData->safetyAlert);

        LOG_INFO("BQ", "Safety rawStatus       : 0x%08lX",
                 (unsigned long)rawData->safetyStatus);

        LOG_INFO("BQ", "PF Alert            : 0x%08lX",
                 (unsigned long)rawData->pfAlert);

        LOG_INFO("BQ", "PF rawStatus           : 0x%08lX",
                 (unsigned long)rawData->pfStatus);

        LOG_INFO("BQ", "Operation rawStatus    : 0x%08lX",
                 (unsigned long)rawData->operationStatus);

//        LOG_INFO("BQ", "Charging rawStatus     : 0x%08lX",
//                 (unsigned long)rawStatus->chargingrawStatus);
//
//        LOG_INFO("BQ", "Gauging rawStatus       : 0x%08lX",
//                 (unsigned long)rawStatus->gaugingrawStatus);

        LOG_INFO("BQ", "Manufacturing rawStatus: 0x%04X",
                 (unsigned int)rawData->manufacturingStatus);

        LOG_INFO("BQ", "Valid Mask          : 0x%08lX",
                 (unsigned long)rawData->validMask);

        LOG_INFO("BQ", "Error Mask          : 0x%08lX",
                 (unsigned long)rawData->errorMask);

        LOG_INFO("BQ", "--------------------------------");

        StatusReportPrinted = 1U;
        lastStatusScanTick = currentTick;
    }

    /* Restart scan after refresh interval */
    if ((StatusReportPrinted != 0U) && ((currentTick - lastStatusScanTick) >=BQ_STATUS_REFRESH_INTERVAL_MS))
    {
        if (BQ41Z90_STATUS_StartMonitoring() == HAL_OK)
        {
        	StatusReportPrinted = 0U;
            LOG_INFO("BQ", "Starting next rawStatus scan");
        }
    }
}


/*
 * This function can be used to scan slave address
 */
/*
 void APP_SMBUS_Scan(void)
 {
 HAL_rawStatusTypeDef rawStatus;
 uint8_t found = 0U;

 LOG_INFO("SMBUS", "Starting address scan...");
 HAL_Delay(100);
 for (uint8_t address = SMBUS_SCAN_START_ADDR;
 address <= SMBUS_SCAN_END_ADDR;
 address++)
 {
 rawStatus = HAL_SMBUS_IsDeviceReady(
 &hsmbus1,
 (uint16_t)(address << 1),
 2U,
 10U
 );

 if (rawStatus == HAL_OK)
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



static void BQ_DataFlashReadTest(void)
{
    HAL_StatusTypeDef status;

    LOG_INFO("DF"," Starting Data Flash read...\r\n");

    status = SVC_BQ41Z90_DF_ReadBlock(
    	BQ_DF_DESIGCAP_ADDRESS,
        BQ_DataFlashReadCallback,
        NULL
    );

    if (status != HAL_OK)
    {
    	LOG_INFO("DF","Request failed: %d\r\n", status);
    }
}


static void BQ_DataFlashReadCallback(HAL_StatusTypeDef status, const uint8_t *data, uint16_t length, void *context)
{
    (void)context;

    if (status != HAL_OK)
    {
        LOG_INFO("DF","Read failed: %d\r\n", status);
        return;
    }

    if (data == NULL)
    {
        LOG_INFO("DF","Invalid response pointer\r\n");
        return;
    }

    LOG_INFO("DF","Read successful\r\n");
    LOG_INFO("DF","Response length: %u\r\n", length);

    /* Print complete response */
    LOG_INFO("DF","Response: ");

    for (uint16_t i = 0; i < length; i++)
    {
        LOG_INFO("DF","%02X ", data[i]);
    }

    /* Check returned starting address */
    if (length >= 2U)
    {
        uint16_t returnedAddress =
            (uint16_t)data[0] |
            ((uint16_t)data[1] << 8);

        LOG_INFO("\r\nDF","Returned address: 0x%04X\r\n",
               returnedAddress);

        if (returnedAddress == BQ_DF_DESIGCAP_ADDRESS)
        {
            LOG_INFO("DF","Address verification PASS\r\n");
        }
        else
        {
            LOG_INFO("DF","Address verification FAIL\r\n");
        }
    }
}

