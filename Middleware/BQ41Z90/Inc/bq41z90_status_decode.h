/*
 * bq41z90_status_decode.h
 *
 *  Created on: 14-Dec-2026
 *      Author: Arvind
 */

#ifndef BQ41Z90_INC_BQ41Z90_STATUS_DECODE_H_
#define BQ41Z90_INC_BQ41Z90_STATUS_DECODE_H_

#ifdef  __cplusplus
extern "C" {
#endif


#include <stdint.h>

//ReadWord
typedef struct
{
    uint16_t CC   : 1;   /* Bit 0: Capacity Scale */
    uint16_t PB   : 1;   /* Bit 1: Primary Battery */
    uint16_t AM   : 1;   /* Bit 7: Alarm Mode */
    uint16_t CHGM : 1;   /* Bit 8: Charger Mode */
    uint16_t CAPM : 1;   /* Bit 9: Capacity Mode */
} BQ41Z90_BatteryModeBits_t;

typedef struct
{
    uint16_t EC   : 4;   /* Bits 0-3: Error Code */
    uint16_t FD   : 1;   /* Bit 4: Fully Discharged */
    uint16_t FC   : 1;   /* Bit 5: Fully Charged */
    uint16_t DSG  : 1;   /* Bit 6: Discharging */
    uint16_t INIT : 1;   /* Bit 7: Initialization */
    uint16_t RTA  : 1;   /* Bit 8: Remaining Time Alarm */
    uint16_t RCA  : 1;   /* Bit 9: Remaining Capacity Alarm */
    uint16_t TDA  : 1;   /* Bit 11: Terminate Discharge Alarm */
    uint16_t OTA  : 1;   /* Bit 12: Overtemperature Alarm */
    uint16_t TCA  : 1;   /* Bit 14: Terminate Charge Alarm */
    uint16_t OCA  : 1;   /* Bit 15: Overcharged Alarm */
} BQ41Z90_BatteryStatusBits_t;

//ReadBlock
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

} BQ41Z90_SafetyStatusFlags_t;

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
    uint8_t very_low_battery_warning			:1;     /* VLB */
    uint8_t condition_flag						:1;     /*  CF */
    uint8_t discharge_relax_state				:1;     /* DSG */
    uint8_t end_of_discharge_voltage_reached	:1;     /* EDV */
    uint8_t cell_balancing_allowed				:1;     /* BAL_EN */
    uint8_t terminate_charge					:1;     /* TC */
    uint8_t terminate_discharge					:1;     /* TD */
    uint8_t fully_charged						:1;     /* FC */
    uint8_t fully_discharged					:1;     /* FD */

} BQ41Z90_GaugingStatusFlags_t;

/* ---------------------------------------------------------
 * IT Status flags - ManufacturerAccess command 0x0056
 * --------------------------------------------------------- */
typedef struct
{
    uint8_t open_circuit_voltage_flat_region		:1;       /* OCVFR */
    uint8_t load_mode								:1;       /* LDMD */
    uint8_t resistance_update_toggle				:1;       /* RX */
    uint8_t qmax_update_toggle						:1;       /* QMax */
    uint8_t discharge_qualified_for_learning		:1;       /* VDQ */
    uint8_t negative_scale_factor_mode				:1;       /* NSFM */
    uint8_t open_circuit_voltage_prediction			:1;       /* OCVPRED */
    uint8_t sleep_mode_qmax_update					:1;       /* SLPQMAX */
    uint8_t dynamic_ztrack_gauging_enabled			:1;       /* QEN */
    uint8_t voltage_ok_for_qmax_update				:1;       /* VOK */
    uint8_t resistance_updates_disabled				:1;       /* R_DIS */
    uint8_t rest_ocv_reading_taken					:1;       /* REST */

} BQ41Z90_ITStatusFlags_t;

/* Combined decoded result */
typedef struct
{
	uint16_t gaugingstatusRaw;
	uint16_t itstatusRaw;
    /* Additional bytes preserved for future analysis */
    uint8_t additionalResponseBytes[2];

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


typedef struct
{
    /* Decoded protection and operation flags */
    BQ41Z90_SafetyAlertFlags_t safetyAlertFlags;
    BQ41Z90_SafetyStatusFlags_t safetyStatusFlags;
    BQ41Z90_PFAlertFlags_t pfAlertFlags;
    BQ41Z90_PFStatusFlags_t pfStatusFlags;
    BQ41Z90_OperationStatusFlags_t operationStatusFlags;
    BQ41Z90_ManufacturingFlags_t manufacturingFlags;

    /* Complete response data */
    BQ41Z90_ChargingData_t chargingData;
    BQ41Z90_GaugingData_t gaugingData;

} BQ41Z90_StatusDecodedData_t;

void BQ41Z90_DecodeBatteryMode(uint16_t rawValue, BQ41Z90_BatteryModeBits_t *flags);
void BQ41Z90_DecodeBatteryStatus(uint16_t rawValue, BQ41Z90_BatteryStatusBits_t *flags);

void BQ41Z90_DecodeSafetyAlert(uint32_t rawStatus, BQ41Z90_SafetyAlertFlags_t *flags);
void BQ41Z90_DecodeSafetyStatus(uint32_t rawStatus,BQ41Z90_SafetyStatusFlags_t *flags);
void BQ41Z90_DecodePFAlert(uint32_t rawStatus, BQ41Z90_PFAlertFlags_t *flags);
void BQ41Z90_DecodePFStatus(uint32_t rawStatus, BQ41Z90_PFStatusFlags_t *flags);
void BQ41Z90_DecodeOperationStatus(uint32_t rawStatus,BQ41Z90_OperationStatusFlags_t *flags);

void BQ41Z90_DecodeTemperatureRange(uint8_t rawStatus, BQ41Z90_TemperatureRangeFlags_t *flags);
void BQ41Z90_DecodeChargingFlags(uint16_t rawStatus, BQ41Z90_ChargingStatusFlags_t *flags);
uint8_t BQ41Z90_DecodeChargingResponse(const uint8_t *data, uint16_t length, BQ41Z90_ChargingData_t *decodedData);

void BQ41Z90_DecodeGaugingStatus(uint16_t rawStatus, BQ41Z90_GaugingStatusFlags_t *flags);
void BQ41Z90_DecodeITStatus(uint16_t rawStatus, BQ41Z90_ITStatusFlags_t *flags);
uint8_t BQ41Z90_DecodeGaugingResponse(const uint8_t *data, uint16_t length, BQ41Z90_GaugingData_t *decodedData);

void BQ41Z90_DecodeManufacturingStatus(uint16_t rawStatus, BQ41Z90_ManufacturingFlags_t *flags);

#ifdef __cplusplus
}
#endif

#endif /* BQ41Z90_INC_BQ41Z90_STATUS_DECODE_H_ */
