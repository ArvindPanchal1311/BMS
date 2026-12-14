/*
 * app_command.c
 *
 *  Created on: 04-Dec-2026
 *      Author: Arvind
 */

#include "app_commnad.h"

#include "gauge_monitor.h"
#include "manufacturer_access.h"
#include "bq41z90_commands.h"

#include "svc_bq41z90.h"
#include "svc_log.h"

#include <string.h>
#include <stdint.h>

/* Manufacturer Access request status */

static volatile uint8_t maRequestActive = 0U;

/* Start Firmware Version request */

static void APP_Command_GetFirmwareVersion(void)
{
    HAL_StatusTypeDef status;

    if (maRequestActive != 0U)
    {
        LOG_WARN("APP_CMD", "Another Manufacturer Access request is active");
        return;
    }

    status = SVC_BQ41Z90_MA_ReadBlock(
        BQ41Z90_MA_CMD_FIRMWARE_VERSION,
        BQ_FWVersionCallback,
        NULL
    );

    if (status == HAL_OK)
    {
        maRequestActive = 1U;
        LOG_INFO("APP_CMD", "Firmware Version request started");
    }
    else
    {
        LOG_ERROR("APP_CMD", "Firmware Version request failed to start");
    }
}

/* Start Chemistry ID request */

static void APP_Command_GetChemistryID(void)
{
    HAL_StatusTypeDef status;

    if (maRequestActive != 0U)
    {
        LOG_WARN("APP_CMD", "Another Manufacturer Access request is active");
        return;
    }

    status = SVC_BQ41Z90_MA_ReadBlock(
        BQ41Z90_MA_CMD_CHEMISTRY_ID,
        BQ_ChemIDCallback,
        NULL
    );

    if (status == HAL_OK)
    {
        maRequestActive = 1U;
        LOG_INFO("APP_CMD", "Chemistry ID request started");
    }
    else
    {
        LOG_ERROR("APP_CMD", "Chemistry ID request failed to start");
    }
}

/* Execute application commands */

bool APP_Command_Execute(const char *command)
{
    if (command == NULL)
    {
        return false;
    }

    if (strcmp(command, "GAUGE START") == 0)
    {
        GAUGE_MONITOR_Start();
        return true;
    }
    else if (strcmp(command, "GAUGE STOP") == 0)
    {
        GAUGE_MONITOR_Stop();
        return true;
    }
    else if (strcmp(command, "GET FW VERSION") == 0)
    {
        APP_Command_GetFirmwareVersion();
        return true;
    }
    else if (strcmp(command, "GET CHEM ID") == 0)
    {
        APP_Command_GetChemistryID();
        return true;
    }
    else if (strcmp(command, "CELL STATUS") == 0)
    {
        //CELL status
    	GAUGE_MONITOR_CellStatusStart();
        return true;
    }

    return false;
}

/* Process asynchronous Manufacturer Access responses */

void APP_Command_Process(void)
{
    /* Firmware Version response */

    if (fwVerReadDone != 0U)
    {
        fwVerReadDone = 0U;
        maRequestActive = 0U;

        if ((fwVerReadStatus == HAL_OK) &&
            (fwVerResponseLength >= APP_FW_VERSION_RESPONSE_SIZE))
        {
            fwVersion = ((uint16_t)fwVerResponse[4] << 8) |
                         (uint16_t)fwVerResponse[5];

            LOG_INFO("APP_CMD", "Firmware Version: 0x%04X", fwVersion);

            LOG_INFO("APP_CMD", "FW Response Length: %u", fwVerResponseLength);
        }
        else
        {
            LOG_ERROR("APP_CMD", "Firmware Version read failed");
        }
    }

    /* Chemistry ID response */

    if (chemReadDone != 0U)
    {
        chemReadDone = 0U;
        maRequestActive = 0U;

        if ((chemReadStatus == HAL_OK) &&
            (chemResponseLength >= APP_CHEM_RESPONSE_SIZE))
        {
            chemID = (uint16_t)chemResponse[2] |
                     ((uint16_t)chemResponse[3] << 8);

            LOG_INFO("APP_CMD", "Chemistry ID: 0x%04X", chemID);

            LOG_INFO("APP_CMD", "Chemistry ID Response Length: %u", chemResponseLength);
        }
        else
        {
            LOG_ERROR("APP_CMD", "Chemistry ID read failed");
        }
    }
}

