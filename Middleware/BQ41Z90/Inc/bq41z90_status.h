
/*
 * bq41z90_safety.h
 *
 * Created on: 10-Dec-2026
 * Author: Arvind
 */

#ifndef BQ41Z90_INC_BQ41Z90_STATUS_H_
#define BQ41Z90_INC_BQ41Z90_STATUS_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "main.h"
#include "bq41z90_status_decode.h"
#include <stdint.h>

/*----------------------------------------------------------
 * Status register index
 *----------------------------------------------------------*/

typedef enum
{
    BQ41Z90_STATUS_SAFETY_ALERT = 0U,
    BQ41Z90_STATUS_SAFETY_STATUS,
    BQ41Z90_STATUS_PF_ALERT,
    BQ41Z90_STATUS_PF_STATUS,
    BQ41Z90_STATUS_OPERATION,
    BQ41Z90_STATUS_CHARGING,
    BQ41Z90_STATUS_GAUGING,
    BQ41Z90_STATUS_MANUFACTURING,
    BQ41Z90_STATUS_COUNT

} BQ41Z90_StatusIndex_t;

/* All eight status registers successfully read */
#define BQ41Z90_STATUS_ALL_VALID    (0x000000FFUL)

/*----------------------------------------------------------
 * Validity mask
 *----------------------------------------------------------*/

#define BQ41Z90_STATUS_VALID_SAFETY_ALERT   (1UL << BQ41Z90_STATUS_SAFETY_ALERT)
#define BQ41Z90_STATUS_VALID_SAFETY_STATUS  (1UL << BQ41Z90_STATUS_SAFETY_STATUS)
#define BQ41Z90_STATUS_VALID_PF_ALERT 		(1UL << BQ41Z90_STATUS_PF_ALERT)
#define BQ41Z90_STATUS_VALID_PF_STATUS 		(1UL << BQ41Z90_STATUS_PF_STATUS)
#define BQ41Z90_STATUS_VALID_OPERATION 		(1UL << BQ41Z90_STATUS_OPERATION)
#define BQ41Z90_STATUS_VALID_CHARGING 		(1UL << BQ41Z90_STATUS_CHARGING)
#define BQ41Z90_STATUS_VALID_GAUGING 		(1UL << BQ41Z90_STATUS_GAUGING)
#define BQ41Z90_STATUS_VALID_MANUFACTURING  (1UL << BQ41Z90_STATUS_MANUFACTURING)

#define BQ41Z90_SAFETY_STATUS_OC_MASK    (1UL << 22)
/*----------------------------------------------------------
 * Safety and status monitoring data
 *----------------------------------------------------------*/

typedef struct
{
    uint32_t safetyAlert;
    uint32_t safetyStatus;

    uint32_t pfAlert;
    uint32_t pfStatus;

    uint32_t operationStatus;

    /* Complete ManufacturerAccess responses, including 2-byte command echo.
     * Charging: 2-byte echo + 5-byte payload = 7 bytes.
     * Gauging:   2-byte echo + 6-byte payload = 8 bytes.
     */
    uint8_t chargingResponse[7];
    uint8_t gaugingResponse[8];

    uint16_t manufacturingStatus;

    /* Reserved for future SBS reads; not populated by this scan. */
    uint16_t batteryMode;
    uint16_t batteryStatus;

    uint32_t validMask;
    uint32_t errorMask;

    /* Set when Safety Status has been read successfully */
    uint8_t valid;

    /* Asynchronous transaction state */
    volatile uint8_t readPending;

} BQ41Z90_StatusRawData_t;

/*----------------------------------------------------------
 * Public APIs
 *----------------------------------------------------------*/

/* Initialize monitoring module */
void BQ41Z90_STATUS_Init(void);

/* Read only Safety Status */
HAL_StatusTypeDef BQ41Z90_STATUS_ReadSafetyStatus(void);

/* Backward-compatible wrapper for existing application call sites. */
HAL_StatusTypeDef BQ41Z90_SAFETY_ReadStatus(void);

/* Start complete status-register scan */
HAL_StatusTypeDef BQ41Z90_STATUS_StartMonitoring(void);

/* Call repeatedly from application main loop */
void BQ41Z90_STATUS_Process(void);

/* Get latest monitoring data */
const BQ41Z90_StatusRawData_t *BQ41Z90_STATUS_GetData(void);

/* Get the latest decoded flags and complete Charging/Gauging data. */
const BQ41Z90_StatusDecodedData_t *BQ41Z90_STATUS_GetDecodedData(void);

/*
 * Conservative raw Safety Status check:
 * 1 = unavailable/read error/non-zero raw Safety Status.
 * This is not an individual fault-bit decoder.
 */
uint8_t BQ41Z90_STATUS_IsSafetyFaultActive(void);

/* Check whether current scan has finished */
uint8_t BQ41Z90_STATUS_IsMonitoringComplete(void);

void BQ41Z90_STATUS_Decode(BQ41Z90_StatusRawData_t *rawData, BQ41Z90_StatusDecodedData_t *decodedData);

#ifdef __cplusplus
}
#endif

#endif /* BQ41Z90_INC_BQ41Z90_STATUS_H_ */
