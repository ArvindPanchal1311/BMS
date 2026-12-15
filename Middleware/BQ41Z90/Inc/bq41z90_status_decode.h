/*
 * bq41z90_status_decode.h
 *
 *  Created on: 14-Dec-2026
 *      Author: Arvind
 */

#ifndef BQ41Z90_INC_BQ41Z90_STATUS_DECODE_H_
#define BQ41Z90_INC_BQ41Z90_STATUS_DECODE_H_

#ifdef  __cplusplus
extern "c" {
#endif


#include <stdint.h>

/* BQ41Z90 ManufacturerAccess status decoders.
 * 1 = active/set, 0 = inactive/clear unless noted otherwise.
 * Reserved bits are deliberately not defined.
 */

/* 0x0050 Safety Alert */
#define DEC_SA_OCDL       (1UL << 29)
#define DEC_SA_COVL       (1UL << 28)
#define DEC_SA_UTD        (1UL << 27)
#define DEC_SA_UTC        (1UL << 26)
#define DEC_SA_PCHGC      (1UL << 25)
#define DEC_SA_CHGV       (1UL << 24)
#define DEC_SA_CHGC       (1UL << 23)
#define DEC_SA_OC         (1UL << 22)
#define DEC_SA_CTOS       (1UL << 21)
#define DEC_SA_PTOS       (1UL << 19)
#define DEC_SA_OTF        (1UL << 16)
#define DEC_SA_DCOT       (1UL << 15)
#define DEC_SA_CUVC       (1UL << 14)
#define DEC_SA_OTD        (1UL << 13)
#define DEC_SA_OTC        (1UL << 12)
#define DEC_SA_ASCDL      (1UL << 11)
#define DEC_SA_ASCCL      (1UL << 9)
#define DEC_SA_AOCDL      (1UL << 7)
#define DEC_SA_AOCD       (1UL << 6)
#define DEC_SA_OCD2       (1UL << 5)
#define DEC_SA_OCD1       (1UL << 4)
#define DEC_SA_OCC2       (1UL << 3)
#define DEC_SA_OCC1       (1UL << 2)
#define DEC_SA_COV        (1UL << 1)
#define DEC_SA_CUV        (1UL << 0)

/* 0x0051 Safety Status (matches existing project bit positions) */
#define DEC_SS_OCDL       (1UL << 29)
#define DEC_SS_COVL       (1UL << 28)
#define DEC_SS_UTD        (1UL << 27)
#define DEC_SS_UTC        (1UL << 26)
#define DEC_SS_PCHGC      (1UL << 25)
#define DEC_SS_CHGV       (1UL << 24)
#define DEC_SS_CHGC       (1UL << 23)
#define DEC_SS_OC         (1UL << 22)
#define DEC_SS_CTO        (1UL << 20)
#define DEC_SS_PTO        (1UL << 18)
#define DEC_SS_HWDF       (1UL << 17)
#define DEC_SS_OTF        (1UL << 16)
#define DEC_SS_DCOT       (1UL << 15)
#define DEC_SS_CUVC       (1UL << 14)
#define DEC_SS_OTD        (1UL << 13)
#define DEC_SS_OTC        (1UL << 12)
#define DEC_SS_ASCDL      (1UL << 11)
#define DEC_SS_ASCD       (1UL << 10)
#define DEC_SS_AOCCL      (1UL << 9)
#define DEC_SS_AOCC       (1UL << 8)
#define DEC_SS_AOCDL      (1UL << 7)
#define DEC_SS_AOCD       (1UL << 6)
#define DEC_SS_OCD2       (1UL << 5)
#define DEC_SS_OCD1       (1UL << 4)
#define DEC_SS_OCC2       (1UL << 3)
#define DEC_SS_OCC1       (1UL << 2)
#define DEC_SS_COV        (1UL << 1)
#define DEC_SS_CUV        (1UL << 0)

/* 0x0052 PF Alert.
 * Bit assignments below follow the TRM field diagram. */
#define DEC_PFA_VSS       (1UL << 30)
#define DEC_PFA_VREF      (1UL << 29)
#define DEC_PFA_TS        (1UL << 28)
#define DEC_PFA_2LVL      (1UL << 22)
#define DEC_PFA_AFEC      (1UL << 21)
#define DEC_PFA_AFER      (1UL << 20)
#define DEC_PFA_FUSE      (1UL << 19)
#define DEC_PFA_OCDL      (1UL << 18)
#define DEC_PFA_DFETF     (1UL << 17)
#define DEC_PFA_CFETF     (1UL << 16)
#define DEC_PFA_ASCDL     (1UL << 15)
#define DEC_PFA_AOCCL     (1UL << 14)
#define DEC_PFA_AOCDL     (1UL << 13)
#define DEC_PFA_VIMA      (1UL << 12)
#define DEC_PFA_VIMR      (1UL << 11)
#define DEC_PFA_CD        (1UL << 10)
#define DEC_PFA_IMP       (1UL << 9)
#define DEC_PFA_CB        (1UL << 8)
#define DEC_PFA_QIM       (1UL << 7)
#define DEC_PFA_SOTF      (1UL << 6)
#define DEC_PFA_COVL      (1UL << 5)
#define DEC_PFA_SOT       (1UL << 4)
#define DEC_PFA_SOCD      (1UL << 3)
#define DEC_PFA_SOCC      (1UL << 2)
#define DEC_PFA_SOV       (1UL << 1)
#define DEC_PFA_SUV       (1UL << 0)

/* 0x0053 PF Status. Bit 24 is omitted (TRM ambiguity). */
#define DEC_PFS_VSS       (1UL << 30)
#define DEC_PFS_VREF      (1UL << 29)
#define DEC_PFS_TS        (1UL << 28)
#define DEC_PFS_TMPC      (1UL << 27)
#define DEC_PFS_DFW       (1UL << 26)
#define DEC_PFS_PFFORCE   (1UL << 25)
#define DEC_PFS_NTC       (1UL << 23)
#define DEC_PFS_2LVL      (1UL << 22)
#define DEC_PFS_AFEC      (1UL << 21)
#define DEC_PFS_AFER      (1UL << 20)
#define DEC_PFS_FUSE      (1UL << 19)
#define DEC_PFS_OCDL      (1UL << 18)
#define DEC_PFS_DFETF     (1UL << 17)
#define DEC_PFS_CFETF     (1UL << 16)
#define DEC_PFS_ASCDL     (1UL << 15)
#define DEC_PFS_AOCCL     (1UL << 14)
#define DEC_PFS_AOCDL     (1UL << 13)
#define DEC_PFS_VIMA      (1UL << 12)
#define DEC_PFS_VIMR      (1UL << 11)
#define DEC_PFS_CD        (1UL << 10)
#define DEC_PFS_IMP       (1UL << 9)
#define DEC_PFS_CB        (1UL << 8)
#define DEC_PFS_QIM       (1UL << 7)
#define DEC_PFS_SOTF      (1UL << 6)
#define DEC_PFS_COVL      (1UL << 5)
#define DEC_PFS_SOT       (1UL << 4)
#define DEC_PFS_SOCD      (1UL << 3)
#define DEC_PFS_SOCC      (1UL << 2)
#define DEC_PFS_SOV       (1UL << 1)
#define DEC_PFS_SUV       (1UL << 0)

/* 0x0054 Operation Status */
#define DEC_OP_IOSHUT     (1UL << 31)
#define DEC_OP_PSSHUT     (1UL << 30)
#define DEC_OP_DISCONN    (1UL << 29)
#define DEC_OP_CB         (1UL << 28)
#define DEC_OP_SLPCC      (1UL << 27)
#define DEC_OP_STORAGEM   (1UL << 26)
#define DEC_OP_SMBLCAL    (1UL << 25)
#define DEC_OP_INIT       (1UL << 24)
#define DEC_OP_SLEEPM     (1UL << 23)
#define DEC_OP_XL         (1UL << 22)
#define DEC_OP_CAL_OFFSET (1UL << 21)
#define DEC_OP_CAL        (1UL << 20)
#define DEC_OP_AUTOCALM   (1UL << 19)
#define DEC_OP_AUTH       (1UL << 18)
#define DEC_OP_LED        (1UL << 17)
#define DEC_OP_SDM        (1UL << 16)
#define DEC_OP_SLEEP      (1UL << 15)
#define DEC_OP_XCHG       (1UL << 14)
#define DEC_OP_XDSG       (1UL << 13)
#define DEC_OP_PF         (1UL << 12)
#define DEC_OP_SS         (1UL << 11)
#define DEC_OP_SDV        (1UL << 10)
#define DEC_OP_SEC_MASK   (3UL << 8)
#define DEC_OP_BTP_INT    (1UL << 7)
#define DEC_OP_EMSHUT     (1UL << 6)
#define DEC_OP_FUSE       (1UL << 5)
#define DEC_OP_ACTHR      (1UL << 4)
#define DEC_OP_PCHG       (1UL << 3)
#define DEC_OP_CHG        (1UL << 2)
#define DEC_OP_DSG        (1UL << 1)
#define DEC_OP_PRES       (1UL << 0)

/* 0x0055 Charging Status */
#define DEC_CHG_DEG_MASK  (3UL << 22)
#define DEC_CHG_ERETM     (1UL << 21)
#define DEC_CHG_ERM       (1UL << 20)
#define DEC_CHG_NCT       (1UL << 19)
#define DEC_CHG_CCC       (1UL << 18)
#define DEC_CHG_CVR       (1UL << 17)
#define DEC_CHG_CCR       (1UL << 16)
#define DEC_CHG_VCT       (1UL << 15)
#define DEC_CHG_MCHG      (1UL << 14)
#define DEC_CHG_SU        (1UL << 13)
#define DEC_CHG_IN        (1UL << 12)
#define DEC_CHG_HV        (1UL << 11)
#define DEC_CHG_MV        (1UL << 10)
#define DEC_CHG_LV        (1UL << 9)
#define DEC_CHG_PV        (1UL << 8)
#define DEC_CHG_OT        (1UL << 6)
#define DEC_CHG_HT        (1UL << 5)
#define DEC_CHG_STH       (1UL << 4)
#define DEC_CHG_RT        (1UL << 3)
#define DEC_CHG_STL       (1UL << 2)
#define DEC_CHG_LT        (1UL << 1)
#define DEC_CHG_UT        (1UL << 0)

/* 0x0056 Gauging Status */
#define DEC_GS_VLB        (1UL << 21)
#define DEC_GS_OCVFR      (1UL << 20)
#define DEC_GS_LDMD       (1UL << 19)
#define DEC_GS_RX         (1UL << 18)
#define DEC_GS_QMAX       (1UL << 17)
#define DEC_GS_VDQ        (1UL << 16)
#define DEC_GS_NSFM       (1UL << 15)
#define DEC_GS_OCVPRED    (1UL << 14)
#define DEC_GS_SLPQMAX    (1UL << 13)
#define DEC_GS_QEN        (1UL << 12)
#define DEC_GS_VOK        (1UL << 11)
#define DEC_GS_R_DIS      (1UL << 10)
#define DEC_GS_REST       (1UL << 8)
#define DEC_GS_CF         (1UL << 7)
#define DEC_GS_DSG        (1UL << 6)
#define DEC_GS_EDV        (1UL << 5)
#define DEC_GS_BAL_EN     (1UL << 4)
#define DEC_GS_TC         (1UL << 3)
#define DEC_GS_TD         (1UL << 2)
#define DEC_GS_FC         (1UL << 1)
#define DEC_GS_FD         (1UL << 0)

/* 0x0057 Manufacturing Status (16-bit) */
#define DEC_MS_CAL_EN     (1U << 15)
#define DEC_MS_LT_TEST    (1U << 14)
#define DEC_MS_LED_EN     (1U << 9)
#define DEC_MS_FUSE_EN    (1U << 8)
#define DEC_MS_BBR_EN     (1U << 7)
#define DEC_MS_PF_EN      (1U << 6)
#define DEC_MS_LF_EN      (1U << 5)
#define DEC_MS_FET_EN     (1U << 4)
#define DEC_MS_GAUGE_EN   (1U << 3)
#define DEC_MS_DSG_EN     (1U << 2)
#define DEC_MS_CHG_EN     (1U << 1)
#define DEC_MS_PCHG_EN    (1U << 0)


typedef struct
{
    /* Safety and Protection Status */
    uint32_t safetyAlert;
    uint32_t safetyStatus;
    uint32_t pfAlert;
    uint32_t pfStatus;

    /* Operation Status */
    uint32_t operationStatus;

    /* Charging Status - 0x0055 */
    uint8_t  temperatureRange;
    uint16_t chargingStatus;

    /* Gauging Status - 0x0056 */
    uint16_t gaugingStatus;
    uint16_t itStatus;

    /* Manufacturing Status - 0x0057 */
    uint16_t manufacturingStatus;

    /* Extracted information */
    uint8_t securityMode;       /* 1=Full Access, 2=Unsealed, 3=Sealed */
    uint8_t degradationMode;    /* 0=None, 1=Cycle count, 2=SOH, 3=Runtime */

} BQ41Z90_StatusDecoded_t;


typedef struct
{
    /* Cell voltage protections */
    uint32_t cell_undervoltage                    : 1;  /* Bit 0 */
    uint32_t cell_overvoltage                     : 1;  /* Bit 1 */
    /* Current protections */
    uint32_t overcurrent_during_charge1           : 1;  /* Bit 2 */
    uint32_t overcurrent_during_charge2           : 1;  /* Bit 3 */
    uint32_t overcurrent_during_discharge1        : 1;  /* Bit 4 */
    uint32_t overcurrent_during_discharge2        : 1;  /* Bit 5 */
    /* AFE current protections */
    uint32_t afe_overcurrent_during_discharge     : 1;  /* Bit 6 */
    uint32_t afe_overcurrent_during_discharge_latch : 1; /* Bit 7 */
    uint32_t afe_short_circuit_during_charge_latch : 1; /* Bit 9 */
    uint32_t afe_short_circuit_during_discharge_latch : 1; /* Bit 11 */
    /* Temperature protections */
    uint32_t overtemperature_during_charge        : 1;  /* Bit 12 */
    uint32_t overtemperature_during_discharge     : 1;  /* Bit 13 */
    uint32_t cell_undervoltage_compensated        : 1;  /* Bit 14 */
    uint32_t delta_cell_overtemperature           : 1;  /* Bit 15 */
    uint32_t fet_overtemperature                 : 1;  /* Bit 16 */
    uint32_t precharge_timeout_suspend            : 1;  /* Bit 19 */
    uint32_t charge_timeout_suspend               : 1;  /* Bit 21 */
    /* Charge protections */
    uint32_t overcharge                          : 1;  /* Bit 22 */
    uint32_t overcharging_current                 : 1;  /* Bit 23 */
    uint32_t overcharging_voltage                 : 1;  /* Bit 24 */
    uint32_t over_precharging_current             : 1;  /* Bit 25 */
    /* Temperature protections */
    uint32_t undertemperature_during_charge       : 1;  /* Bit 26 */
    uint32_t undertemperature_during_discharge    : 1;  /* Bit 27 */
    /* Latched protections */
    uint32_t cell_overvoltage_latch               : 1;  /* Bit 28 */
    uint32_t overcurrent_during_discharge_latch   : 1;  /* Bit 29 */
} BQ41Z90_SafetyAlertFlags_t;

typedef struct
{
    /* Cell voltage protections */
    uint32_t cell_undervoltage                 : 1;  /* Bit 0 */
    uint32_t cell_overvoltage                  : 1;  /* Bit 1 */
    /* Current protections */
    uint32_t overcurrent_during_charge1        : 1;  /* Bit 2 */
    uint32_t overcurrent_during_charge2        : 1;  /* Bit 3 */
    uint32_t overcurrent_during_discharge1     : 1;  /* Bit 4 */
    uint32_t overcurrent_during_discharge2     : 1;  /* Bit 5 */
    /* AFE current protections */
    uint32_t afe_overcurrent_during_discharge  : 1;  /* Bit 6 */
    uint32_t afe_overcurrent_during_discharge_latch : 1; /* Bit 7 */
    uint32_t afe_overcurrent_during_charge     : 1;  /* Bit 8 */
    uint32_t afe_overcurrent_during_charge_latch : 1; /* Bit 9 */
    /* AFE short-circuit protections */
    uint32_t afe_short_circuit_during_discharge : 1; /* Bit 10 */
    uint32_t afe_short_circuit_during_discharge_latch : 1; /* Bit 11 */
    /* Temperature protections */
    uint32_t overtemperature_during_charge     : 1;  /* Bit 12 */
    uint32_t overtemperature_during_discharge  : 1;  /* Bit 13 */
    uint32_t cell_undervoltage_compensated     : 1;  /* Bit 14 */
    /* Additional protections */
    uint32_t fet_overtemperature               : 1;  /* Bit 16 */
    uint32_t hardware_defect                    : 1;  /* Bit 17 */
    uint32_t precharge_timeout                  : 1;  /* Bit 18 */
    uint32_t charge_timeout                    : 1;  /* Bit 20 */
    uint32_t overcharge                        : 1;  /* Bit 22 */
    uint32_t overcharging_current               : 1;  /* Bit 23 */
    uint32_t overcharging_voltage               : 1;  /* Bit 24 */
    uint32_t over_precharging_current           : 1;  /* Bit 25 */
    uint32_t undertemperature_during_charge     : 1;  /* Bit 26 */
    uint32_t undertemperature_during_discharge  : 1;  /* Bit 27 */
    uint32_t cell_overvoltage_latch             : 1;  /* Bit 28 */
    uint32_t overcurrent_during_discharge_latch : 1;  /* Bit 29 */

} BQ41Z90_SafetyFlags_t;

typedef struct
{
    /* Internal hardware alerts */
    uint32_t vss_failure                    : 1; /* Bit 30 */
    uint32_t voltage_reference_failure     : 1; /* Bit 29 */
    uint32_t thermistor_failure            : 1; /* Bit 28 */
    uint32_t tmp468_comm_failure		 	 : 1; /* Bit 27 */
    uint32_t second_level_protector_failure : 1; /* Bit 22 */
    uint32_t afe_communication_failure     : 1; /* Bit 21 */
    uint32_t afe_register_failure          : 1; /* Bit 20 */
    uint32_t chemical_fuse_failure         : 1; /* Bit 19 */
    uint32_t overcurrent_during_discharge  : 1; /* Bit 18 */
    uint32_t discharge_fet_failure         : 1; /* Bit 17 */
    uint32_t charge_fet_failure            : 1; /* Bit 16 */
    /* Protection and battery alerts */
    uint32_t short_circuit_during_discharge : 1; /* Bit 15 */
    uint32_t afe_overcurrent_during_charge : 1; /* Bit 14 */
    uint32_t afe_overcurrent_during_discharge : 1; /* Bit 13 */
    uint32_t voltage_imbalance_pack_active : 1; /* Bit 12 */
    uint32_t voltage_imbalance_pack_at_rest : 1; /* Bit 11 */
    uint32_t capacity_degradation          : 1; /* Bit 10 */
    uint32_t impedance_failure             : 1; /* Bit 9 */
    uint32_t cell_balancing_failure        : 1; /* Bit 8 */
    uint32_t qmax_imbalance_failure        : 1; /* Bit 7 */
    uint32_t safety_overtemperature_fet    : 1; /* Bit 6 */
    uint32_t cell_overvoltage_latch        : 1; /* Bit 5 */
    uint32_t safety_overtemperature_cell   : 1; /* Bit 4 */
    uint32_t safety_overcurrent_discharge  : 1; /* Bit 3 */
    uint32_t safety_overcurrent_charge     : 1; /* Bit 2 */
    uint32_t safety_cell_overvoltage       : 1; /* Bit 1 */
    uint32_t safety_cell_undervoltage      : 1; /* Bit 0 */

} BQ41Z90_PFAlertFlags_t;

typedef struct
{
    /* Internal hardware failures */
    uint32_t vss_failure                         : 1; /* Bit 30 */
    uint32_t voltage_reference_failure            : 1; /* Bit 29 */
    uint32_t thermistor_failure                   : 1; /* Bit 28 */
    uint32_t tmp468_communication_failure         : 1; /* Bit 27 */
    uint32_t data_flash_wearout_failure           : 1; /* Bit 26 */
    uint32_t manual_permanent_failure             : 1; /* Bit 25 */
    uint32_t ntc_failure                          : 1; /* Bit 23 */
    uint32_t second_level_protector_failure       : 1; /* Bit 22 */
    uint32_t afe_communication_failure            : 1; /* Bit 21 */
    uint32_t afe_register_failure                 : 1; /* Bit 20 */
    uint32_t chemical_fuse_failure                : 1; /* Bit 19 */
    uint32_t overcurrent_during_discharge   	  : 1; /* Bit 18 */
    uint32_t discharge_fet_failure                : 1; /* Bit 17 */
    uint32_t charge_fet_failure                   : 1; /* Bit 16 */
    /* Protection and battery failures */
    uint32_t short_circuit_during_discharge : 1; /* Bit 15 */
    uint32_t afe_overcurrent_during_charge  : 1; /* Bit 14 */
    uint32_t afe_overcurrent_during_discharge : 1; /* Bit 13 */
    uint32_t voltage_imbalance_pack_active        : 1; /* Bit 12 */
    uint32_t voltage_imbalance_pack_at_rest       : 1; /* Bit 11 */
    uint32_t capacity_degradation_failure         : 1; /* Bit 10 */
    uint32_t impedance_failure                    : 1; /* Bit 9 */
    uint32_t cell_balancing_failure               : 1; /* Bit 8 */
    uint32_t qmax_imbalance_failure               : 1; /* Bit 7 */
    uint32_t safety_overtemperature_fet_failure   : 1; /* Bit 6 */
    uint32_t cell_overvoltage_latch               : 1; /* Bit 5 */
    uint32_t safety_overtemperature_cell_failure  : 1; /* Bit 4 */
    uint32_t safety_overcurrent_discharge_failure : 1; /* Bit 3 */
    uint32_t safety_overcurrent_charge_failure    : 1; /* Bit 2 */
    uint32_t safety_cell_overvoltage_failure      : 1; /* Bit 1 */
    uint32_t safety_cell_undervoltage_failure     : 1; /* Bit 0 */

} BQ41Z90_PFStatusFlags_t;

typedef struct
{
    uint32_t io_based_shutdown                  : 1; /* Bit 31 */
    uint32_t power_saving_shutdown              : 1; /* Bit 30 */
    uint32_t system_disconnect                  : 1; /* Bit 29 */
    uint32_t cell_balancing_status              : 1; /* Bit 28 */
    uint32_t coulomb_counter_sleep_measurement  : 1; /* Bit 27 */
    uint32_t storage_mode                       : 1; /* Bit 26 */
    uint32_t automatic_coulomb_counter_calibration_low_bus : 1; /* Bit 25 */
    uint32_t initialization_after_reset         : 1; /* Bit 24 */
    uint32_t sleep_mode_command                  : 1; /* Bit 23 */
    uint32_t smbus_400khz_mode                  : 1; /* Bit 22 */
    uint32_t calibration_offset_data_available  : 1; /* Bit 21 */
    uint32_t calibration_data_available         : 1; /* Bit 20 */
    uint32_t automatic_coulomb_counter_offset_calibration : 1; /* Bit 19 */
    uint32_t authentication_in_progress         : 1; /* Bit 18 */
    uint32_t led_display_on                     : 1; /* Bit 17 */
    uint32_t shutdown_command_active            : 1; /* Bit 16 */

    uint32_t sleep_conditions_met               : 1; /* Bit 15 */
    uint32_t charging_disabled                  : 1; /* Bit 14 */
    uint32_t discharging_disabled               : 1; /* Bit 13 */
    uint32_t permanent_failure_mode_status      : 1; /* Bit 12 */
    uint32_t safety_status_active               : 1; /* Bit 11 */
    uint32_t low_battery_stack_voltage_shutdown : 1; /* Bit 10 */
    uint32_t security_mode                      : 2; /* Bits 9–8 */
    uint32_t battery_trip_point_interrupt       : 1; /* Bit 7 */
    uint32_t emergency_fet_shutdown             : 1; /* Bit 6 */
    uint32_t fuse_status                        : 1; /* Bit 5 */
    uint32_t accumulated_charge_threshold       : 1; /* Bit 4 */
    uint32_t precharge_fet_status               : 1; /* Bit 3 */
    uint32_t charge_fet_status                  : 1; /* Bit 2 */
    uint32_t discharge_fet_status               : 1; /* Bit 1 */
    uint32_t system_present_low                 : 1; /* Bit 0 */

} BQ41Z90_OperationStatusFlags_t;


/* ---------------------------------------------------------
 * Temperature Range Flags
 * Response Bytes 1
 * 8-bit field corresponding to TRM bits 0-6  7th bit is reserved
 * --------------------------------------------------------- */
typedef struct
{
    uint8_t under_temperature			:1;   /* Bit 0 - UT */
    uint8_t low_temperature				:1;   /* Bit 1 - LT */
    uint8_t standard_temperature_low    :1;   /* Bit 2 - STL */
    uint8_t recommended_temperature     :1;   /* Bit 3 - RT */
    uint8_t standard_temperature_high   :1;   /* Bit 4 - STH */
    uint8_t high_temperature            :1;   /* Bit 5 - HT */
    uint8_t over_temperature            :1;   /* Bit 6 - OT */

} BQ41Z90_TemperatureRangeFlags_t;

/* ---------------------------------------------------------
 * Charging Status Flags
 * Response Bytes 2-3
 * 16-bit field corresponding to TRM bits 8-23
 * --------------------------------------------------------- */
typedef struct
{
    /* Original TRM bits 8-15 */
	uint8_t precharge_voltage_region 	:1; /* Bit 0  - PV */
	uint8_t low_voltage_region 			:1; /* Bit 1  - LV */
	uint8_t medium_voltage_region 		:1; /* Bit 2  - MV */
	uint8_t high_voltage_region 		:1; /* Bit 3  - HV */
	uint8_t charge_inhibit 				:1; /* Bit 4  - IN */
	uint8_t suspend_charge 				:1; /* Bit 5  - SU */
	uint8_t maintenance_charge 			:1; /* Bit 6  - MCHG */
	uint8_t charge_termination 			:1; /* Bit 7  - VCT */

    /* Original TRM bits 16-23 */
	uint8_t charging_current_rate_of_change 		:1; /* Bit 8  - CCR */
	uint8_t charging_voltage_rate_of_change 		:1; /* Bit 9  - CVR */
	uint8_t charging_loss_compensation 				:1; /* Bit 10 - CCC */
	uint8_t elevated_rsoc_mode 						:1; /* Bit 11 - ERM */
	uint8_t near_charge_termination 				:1; /* Bit 12 - NCT */
	uint8_t elevated_rsoc_temperature_mode 			:1; /* Bit 13 - ERETM */
	uint8_t degradation_mode 						:2; /* Bits 14-15 - DEG1:DEG0 */

} BQ41Z90_ChargingStatusFlags_t;

/* Combined Charging Data */
typedef struct
{
	//Optional
    uint8_t temperatureRangeRaw;
    uint16_t chargingStatusRaw;

    /* Additional bytes preserved for future analysis */
    uint8_t additionalResponseBytes[2];

    BQ41Z90_TemperatureRangeFlags_t temperature;
    BQ41Z90_ChargingStatusFlags_t charging;

} BQ41Z90_ChargingData_t;



typedef struct
{
    uint8_t very_low_battery_warning			:1;     /* Bit 21 - VLB */
    uint8_t condition_flag						:1;     /* Bit 7  - CF */
    uint8_t discharge_relax_state				:1;     /* Bit 6  - DSG */
    uint8_t end_of_discharge_voltage_reached	:1;     /* Bit 5 - EDV */
    uint8_t cell_balancing_allowed				:1;     /* Bit 4  - BAL_EN */
    uint8_t terminate_charge					:1;     /* Bit 3  - TC */
    uint8_t terminate_discharge					:1;     /* Bit 2  - TD */
    uint8_t fully_charged						:1;     /* Bit 1  - FC */
    uint8_t fully_discharged					:1;     /* Bit 0  - FD */

} BQ41Z90_GaugingStatusFlags_t;

/* ---------------------------------------------------------
 * IT Status flags - ManufacturerAccess command 0x0056
 * --------------------------------------------------------- */
typedef struct
{
    uint8_t open_circuit_voltage_flat_region		:1;       /* Bit 20 - OCVFR */
    uint8_t load_mode								:1;       /* Bit 19 - LDMD */
    uint8_t resistance_update_toggle				:1;       /* Bit 18 - RX */
    uint8_t qmax_update_toggle						:1;       /* Bit 17 - QMax */
    uint8_t discharge_qualified_for_learning		:1;       /* Bit 16 - VDQ */
    uint8_t negative_scale_factor_mode				:1;       /* Bit 15 - NSFM */
    uint8_t open_circuit_voltage_prediction			:1;       /* Bit 14 - OCVPRED */
    uint8_t sleep_mode_qmax_update					:1;       /* Bit 13 - SLPQMAX */
    uint8_t dynamic_ztrack_gauging_enabled			:1;       /* Bit 12 - QEN */
    uint8_t voltage_ok_for_qmax_update				:1;       /* Bit 11 - VOK */
    uint8_t resistance_updates_disabled				:1;       /* Bit 10 - R_DIS */
    uint8_t rest_ocv_reading_taken					:1;       /* Bit 8 - REST */

} BQ41Z90_ITStatusFlags_t;

/* Combined decoded result */
typedef struct
{
    BQ41Z90_GaugingStatusFlags_t gauging;
    BQ41Z90_ITStatusFlags_t      it;

} BQ41Z90_GaugingData_t;


/* ---------------------------------------------------------
 * Manufacturing Status flags - ManufacturerAccess command 0x0057
 * --------------------------------------------------------- */
typedef struct
{
    uint8_t calibration_mode_enabled			:1;    /* Bit 15 - CAL_EN */
    uint8_t lifetime_speed_up_mode_enabled		:1;    /* Bit 14 - LT_TEST */
    uint8_t pre_discharge_fet_test_enabled		:1;    /* Bit 12 - PDSG_TST */
    uint8_t automatic_charge_enabled			:1;    /* Bit 11 - ACCHG_EN */
    uint8_t automatic_discharge_enabled			:1;    /* Bit 10 - ACDSG_EN */
    uint8_t led_display_enabled					:1;    /* Bit 9  - LED_EN */
    uint8_t fuse_action_enabled					:1;    /* Bit 8  - FUSE_EN */
    uint8_t black_box_recorder_enabled			:1;    /* Bit 7  - BBR_EN */
    uint8_t permanent_failure_enabled			:1;    /* Bit 6  - PF_EN */
    uint8_t lifetime_data_collection_enabled	:1;    /* Bit 5  - LF_EN */
    uint8_t all_fet_actions_enabled				:1;    /* Bit 4  - FET_EN */
    uint8_t gas_gauging_enabled					:1;    /* Bit 3  - GAUGE_EN */
    uint8_t discharge_fet_test_enabled			:1;    /* Bit 2  - DSG_EN */
    uint8_t charge_fet_test_enabled				:1;    /* Bit 1  - CHG_EN */
    uint8_t precharge_fet_test_enabled			:1;    /* Bit 0  - PCHG_EN */

} BQ41Z90_ManufacturingFlags_t;


void BQ41Z90_STATUS_Decode(const uint32_t raw[7], uint16_t manufacturingStatus, BQ41Z90_StatusDecoded_t *decoded);

void BQ41Z90_DecodeSafetyAlert(uint32_t rawStatus, BQ41Z90_SafetyAlertFlags_t *flags);
void BQ41Z90_DecodeSafetyStatus(uint32_t rawStatus,BQ41Z90_SafetyFlags_t *flags);
void BQ41Z90_DecodePFAlert(uint32_t rawStatus, BQ41Z90_PFAlertFlags_t *flags);
void BQ41Z90_DecodePFStatus(uint32_t rawStatus, BQ41Z90_PFStatusFlags_t *flags);
void BQ41Z90_DecodeOperationStatus(uint32_t rawStatus,BQ41Z90_OperationStatusFlags_t *flags);

void BQ41Z90_DecodeTemperatureRange(uint8_t rawStatus, BQ41Z90_TemperatureRangeFlags_t *flags);
void BQ41Z90_DecodeChargingFlags(uint16_t rawStatus, BQ41Z90_ChargingStatusFlags_t *flags);
uint8_t BQ41Z90_DecodeChargingResponse(const uint8_t *data, uint16_t length, BQ41Z90_ChargingData_t *decodedData);

void BQ41Z90_DecodeGaugingStatus(uint32_t rawStatus, BQ41Z90_GaugingData_t *data);

#ifdef __cplusplus
}
#endif

#endif /* BQ41Z90_INC_BQ41Z90_STATUS_DECODE_H_ */
