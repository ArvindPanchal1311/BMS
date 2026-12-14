/*
 * bq41z90_commands.h
 *
 *  Created on: 10-Dec-2026
 *      Author: Arvind
 */

#ifndef INC_BQ41Z90_COMMANDS_H_
#define INC_BQ41Z90_COMMANDS_H_

#include <stdint.h>

/*=========================================================
 * DEVICE CONFIGURATION
 *=========================================================*/

#define BQ41Z90_I2C_ADDRESS                  0x0BU


/*=========================================================
 * SBS COMMAND INTERFACE
 *=========================================================*/

#define BQ41Z90_SBS_CMD_MANUFACTURER_ACCESS  0x00U
#define BQ41Z90_SBS_CMD_MANUFACTURER_DATA    0x23U
#define BQ41Z90_SBS_CMD_MANUFACTURER_BLOCK   0x44U

#define BQ41Z90_SBS_CMD_TEMPERATURE          0x08U
#define BQ41Z90_SBS_CMD_VOLTAGE              0x09U
#define BQ41Z90_SBS_CMD_CURRENT              0x0AU
#define BQ41Z90_SBS_CMD_RELATIVE_SOC         0x0DU
#define BQ41Z90_SBS_CMD_REMAINING_CAP        0x0FU
#define BQ41Z90_SBS_CMD_FULL_CHARGE_CAP      0x10U
#define BQ41Z90_SBS_CMD_CHARGING_CURRENT     0x14U
#define BQ41Z90_SBS_CMD_CHARGING_VOLTAGE     0x15U
#define BQ41Z90_SBS_CMD_BATTERY_STATUS       0x16U


/*=========================================================
 * MANUFACTURER ACCESS SUBCOMMANDS
 *=========================================================*/

#define BQ41Z90_MA_CMD_FIRMWARE_VERSION       0x0002U
#define BQ41Z90_MA_CMD_CHEMISTRY_ID           0x0006U

#define BQ41Z90_MA_CMD_SAFETY_ALERT           0x0050U
#define BQ41Z90_MA_CMD_SAFETY_STATUS          0x0051U
#define BQ41Z90_MA_CMD_PF_ALERT              0x0052U
#define BQ41Z90_MA_CMD_PF_STATUS             0x0053U
#define BQ41Z90_MA_CMD_OPERATION_STATUS       0x0054U
#define BQ41Z90_MA_CMD_CHARGING_STATUS        0x0055U
#define BQ41Z90_MA_CMD_MANUFACTURING_STATUS   0x0057U


/*=========================================================
 * FET CONTROL SUBCOMMANDS
 *=========================================================*/

#define BQ41Z90_MA_CMD_PCHG_FET_TOGGLE        0x001EU
#define BQ41Z90_MA_CMD_CHG_FET_TOGGLE         0x001FU
#define BQ41Z90_MA_CMD_DSG_FET_TOGGLE         0x0020U
#define BQ41Z90_MA_CMD_FET_EN                0x0022U
#define BQ41Z90_MA_CMD_FET_CONTROL            0x0097U

/* BQ41Z90 status commands */
#define BQ41Z90_MA_CMD_SAFETY_ALERT          0x0050U   //50 00 00 00 00 00
#define BQ41Z90_MA_CMD_SAFETY_STATUS         0x0051U	//51 00 00 00 00 00
#define BQ41Z90_MA_CMD_PF_ALERT              0x0052U	//52 00 00 00 00 00
#define BQ41Z90_MA_CMD_PF_STATUS             0x0053U	//53 00 00 00 00 00
#define BQ41Z90_MA_CMD_OPERATION_STATUS      0x0054U	//54 00 01 63 00 00
#define BQ41Z90_MA_CMD_CHARGING_STATUS        0x0055U	//55 00 10 08 00 08 08
#define BQ41Z90_MA_CMD_GAUGING_STATUS         0x0056U	//56 00 D0 00 01 00 00 00
#define BQ41Z90_MA_CMD_MANUFACTURING_STATUS   0x0057U	//57 00 20 02

/*=========================================================
 * MAC CELL DATA
 *=========================================================*/

#define BQ41Z90_GAUGE_MAC_IVT_DATA_BASE           0x0300U
#define BQ41Z90_GAUGE_MAC_CELL_DATA_SIZE      34U
#define BQ41Z90_MA_MAX_RESPONSE_SIZE		  34U


/*=========================================================
 * FUTURE COMMAND CATEGORIES
 *=========================================================*/

/* Protection configuration */
/* Charging configuration */
/* Permanent failure management */
/* Gauge configuration */
/* Calibration */
/* Authentication */
/* Device control */



/*=========================================================
 * SAFETY STATUS (0x0051) - 32 BIT FLAGS
 *=========================================================*/

#define BQ41Z90_SAFETY_CUV       (1UL << 0)
#define BQ41Z90_SAFETY_COV       (1UL << 1)
#define BQ41Z90_SAFETY_OCC1      (1UL << 2)
#define BQ41Z90_SAFETY_OCC2      (1UL << 3)
#define BQ41Z90_SAFETY_OCD1      (1UL << 4)
#define BQ41Z90_SAFETY_OCD2      (1UL << 5)
#define BQ41Z90_SAFETY_AOCD      (1UL << 6)
#define BQ41Z90_SAFETY_AOCDL     (1UL << 7)
#define BQ41Z90_SAFETY_AOCC      (1UL << 8)
#define BQ41Z90_SAFETY_AOCCL     (1UL << 9)
#define BQ41Z90_SAFETY_ASCD      (1UL << 10)
#define BQ41Z90_SAFETY_ASCDL     (1UL << 11)
#define BQ41Z90_SAFETY_OTC       (1UL << 12)
#define BQ41Z90_SAFETY_OTD       (1UL << 13)
#define BQ41Z90_SAFETY_CUVC      (1UL << 14)

#define BQ41Z90_SAFETY_OTF       (1UL << 16)
#define BQ41Z90_SAFETY_HWDF      (1UL << 17)
#define BQ41Z90_SAFETY_PTO       (1UL << 18)
#define BQ41Z90_SAFETY_CTO       (1UL << 20)
#define BQ41Z90_SAFETY_OC        (1UL << 22)
#define BQ41Z90_SAFETY_CHGC      (1UL << 23)
#define BQ41Z90_SAFETY_CHGV      (1UL << 24)
#define BQ41Z90_SAFETY_PCHGC     (1UL << 25)
#define BQ41Z90_SAFETY_UTC       (1UL << 26)
#define BQ41Z90_SAFETY_UTD       (1UL << 27)
#define BQ41Z90_SAFETY_COVL      (1UL << 28)
#define BQ41Z90_SAFETY_OCDL      (1UL << 29)

#endif /* INC_BQ41Z90_COMMANDS_H_ */

