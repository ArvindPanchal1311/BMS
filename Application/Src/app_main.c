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
#include "bq41z90_safety.h"
#include <stdint.h>

#define BQ_STATUS_REFRESH_INTERVAL_MS    2000U

static uint8_t statusReportPrinted = 0U;
static uint32_t lastStatusScanTick = 0U;
static uint32_t heartbeatTick = 0U;

extern SMBUS_HandleTypeDef hsmbus1;

static BQ41Z90_SafetyFlags_t safetyFlags;

static void BQ41Z90_DecodeSafetyStatus(uint32_t status)
{
    safetyFlags.overcharge = ((status & BQ41Z90_SAFETY_STATUS_OC_MASK) != 0U) ? 1U : 0U;
}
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

    BQ41Z90_SAFETY_Init();

    GAUGE_MONITOR_Init();

    statusReportPrinted = 0U;
    lastStatusScanTick = HAL_GetTick();

    if (BQ41Z90_SAFETY_StartMonitoring() == HAL_OK)
    {
        LOG_INFO("BQ", "Initial status scan started");
    }
}

/* Application processing */

void APP_Main_Process(void)
{
    const BQ41Z90_SafetyData_t *status;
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
    BQ41Z90_SAFETY_Process();

    /*
     * Do not run GAUGE_MONITOR_Process() simultaneously
     * until SMBus transaction arbitration is implemented.
     */
//    GAUGE_MONITOR_Process();

    /* Print once after scan completion */
    if ((BQ41Z90_SAFETY_IsMonitoringComplete() != 0U) && (statusReportPrinted == 0U))
    {
        status = BQ41Z90_SAFETY_GetData();

        LOG_INFO("BQ", "--------------------------------");

        LOG_INFO("BQ", "Safety Alert        : 0x%08lX",
                 (unsigned long)status->safetyAlert);

        LOG_INFO("BQ", "Safety Status       : 0x%08lX",
                 (unsigned long)status->safetyStatus);

        LOG_INFO("BQ", "PF Alert            : 0x%08lX",
                 (unsigned long)status->pfAlert);

        LOG_INFO("BQ", "PF Status           : 0x%08lX",
                 (unsigned long)status->pfStatus);

        LOG_INFO("BQ", "Operation Status    : 0x%08lX",
                 (unsigned long)status->operationStatus);

        LOG_INFO("BQ", "Charging Status     : 0x%08lX",
                 (unsigned long)status->chargingStatus);

        LOG_INFO("BQ", "Gauging Status       : 0x%08lX",
                 (unsigned long)status->gaugingStatus);

        LOG_INFO("BQ", "Manufacturing Status: 0x%04X",
                 (unsigned int)status->manufacturingStatus);

        LOG_INFO("BQ", "Valid Mask          : 0x%08lX",
                 (unsigned long)status->validMask);

        LOG_INFO("BQ", "Error Mask          : 0x%08lX",
                 (unsigned long)status->errorMask);

        LOG_INFO("BQ", "--------------------------------");

        BQ41Z90_DecodeSafetyStatus(status->safetyStatus);

        LOG_INFO("BQ", "Overcharge (OC): %s", safetyFlags.overcharge ? "ACTIVE" : "INACTIVE");

        statusReportPrinted = 1U;
        lastStatusScanTick = currentTick;
    }

    /* Restart scan after refresh interval */
    if ((statusReportPrinted != 0U) && ((currentTick - lastStatusScanTick) >=BQ_STATUS_REFRESH_INTERVAL_MS))
    {
        if (BQ41Z90_SAFETY_StartMonitoring() == HAL_OK)
        {
            statusReportPrinted = 0U;
            LOG_INFO("BQ", "Starting next status scan");
        }
    }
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
