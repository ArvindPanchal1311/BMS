/*
 * bq41z90_status_decode.c
 *
 *  Created on: 14-Dec-2026
 *      Author: Arvind
 */

#include "bq41z90_status_decode.h"
#include "bq41z90_status.h"
#include <string.h>


void BQ41Z90_DecodeBatteryMode(uint16_t rawValue, BQ41Z90_BatteryModeBits_t *flags)
{
	if (flags == NULL)
	{
		return;
	}
	flags->CC   = (rawValue >> 0) & 0x01U;
	flags->PB   = (rawValue >> 1) & 0x01U;
	flags->AM   = (rawValue >> 7) & 0x01U;
	flags->CHGM = (rawValue >> 8) & 0x01U;
	flags->CAPM = (rawValue >> 9) & 0x01U;
}
void BQ41Z90_DecodeBatteryStatus(uint16_t rawValue, BQ41Z90_BatteryStatusBits_t *flags)
{
	if (flags == NULL)
	{
		return;
	}
	flags->EC   = (rawValue >> 0)  & 0x0FU;
	flags->FD   = (rawValue >> 4)  & 0x01U;
	flags->FC   = (rawValue >> 5)  & 0x01U;
	flags->DSG  = (rawValue >> 6)  & 0x01U;
	flags->INIT = (rawValue >> 7)  & 0x01U;
	flags->RTA  = (rawValue >> 8)  & 0x01U;
	flags->RCA  = (rawValue >> 9)  & 0x01U;
	flags->TDA  = (rawValue >> 11) & 0x01U;
	flags->OTA  = (rawValue >> 12) & 0x01U;
	flags->TCA  = (rawValue >> 14) & 0x01U;
	flags->OCA  = (rawValue >> 15) & 0x01U;
}

void BQ41Z90_DecodeSafetyAlert(uint32_t rawStatus, BQ41Z90_SafetyAlertFlags_t *flags)
{
	if (flags == NULL)
	{
		return;
	}
	flags->cell_undervoltage = (rawStatus >> 0U) & 1U;
	flags->cell_overvoltage = (rawStatus >> 1U) & 1U;
	flags->overcurrent_during_charge1 = (rawStatus >> 2U) & 1U;
	flags->overcurrent_during_charge2 = (rawStatus >> 3U) & 1U;
	flags->overcurrent_during_discharge1 = (rawStatus >> 4U) & 1U;
	flags->overcurrent_during_discharge2 = (rawStatus >> 5U) & 1U;
	flags->afe_overcurrent_during_discharge = (rawStatus >> 6U) & 1U;
	flags->afe_overcurrent_during_discharge_latch = (rawStatus >> 7U) & 1U;
	flags->afe_short_circuit_during_charge_latch = (rawStatus >> 9U) & 1U;
	flags->afe_short_circuit_during_discharge_latch = (rawStatus >> 11U) & 1U;
	flags->overtemperature_during_charge = (rawStatus >> 12U) & 1U;
	flags->overtemperature_during_discharge = (rawStatus >> 13U) & 1U;
	flags->cell_undervoltage_compensated = (rawStatus >> 14U) & 1U;
	flags->delta_cell_overtemperature = (rawStatus >> 15U) & 1U;
	flags->fet_overtemperature = (rawStatus >> 16U) & 1U;
	flags->precharge_timeout_suspend = (rawStatus >> 19U) & 1U;
	flags->charge_timeout_suspend = (rawStatus >> 21U) & 1U;
	flags->overcharge = (rawStatus >> 22U) & 1U;
	flags->overcharging_current = (rawStatus >> 23U) & 1U;
	flags->overcharging_voltage = (rawStatus >> 24U) & 1U;
	flags->over_precharging_current = (rawStatus >> 25U) & 1U;
	flags->undertemperature_during_charge = (rawStatus >> 26U) & 1U;
	flags->undertemperature_during_discharge = (rawStatus >> 27U) & 1U;
	flags->cell_overvoltage_latch = (rawStatus >> 28U) & 1U;
	flags->overcurrent_during_discharge_latch = (rawStatus >> 29U) & 1U;
}

void BQ41Z90_DecodeSafetyStatus(uint32_t rawStatus,BQ41Z90_SafetyStatusFlags_t *flags)
{
	if (flags == NULL)
	{
		return;
	}
	flags->cell_undervoltage = (rawStatus >> 0U) & 1U;
	flags->cell_overvoltage = (rawStatus >> 1U) & 1U;
	flags->overcurrent_during_charge1 = (rawStatus >> 2U) & 1U;
	flags->overcurrent_during_charge2 = (rawStatus >> 3U) & 1U;
	flags->overcurrent_during_discharge1 = (rawStatus >> 4U) & 1U;
	flags->overcurrent_during_discharge2 = (rawStatus >> 5U) & 1U;
	flags->afe_overcurrent_during_discharge = (rawStatus >> 6U) & 1U;
	flags->afe_overcurrent_during_discharge_latch = (rawStatus >> 7U) & 1U;
	flags->afe_overcurrent_during_charge = (rawStatus >> 8U) & 1U;
	flags->afe_overcurrent_during_charge_latch = (rawStatus >> 9U) & 1U;
	flags->afe_short_circuit_during_discharge = (rawStatus >> 10U) & 1U;
	flags->afe_short_circuit_during_discharge_latch = (rawStatus >> 11U) & 1U;
	flags->overtemperature_during_charge = (rawStatus >> 12U) & 1U;
	flags->overtemperature_during_discharge = (rawStatus >> 13U) & 1U;
	flags->cell_undervoltage_compensated = (rawStatus >> 14U) & 1U;
	flags->fet_overtemperature = (rawStatus >> 16U) & 1U;
	flags->hardware_defect = (rawStatus >> 17U) & 1U;
	flags->precharge_timeout = (rawStatus >> 18U) & 1U;
	flags->charge_timeout = (rawStatus >> 20U) & 1U;
	flags->overcharge = (rawStatus >> 22U) & 1U;
	flags->overcharging_current = (rawStatus >> 23U) & 1U;
	flags->overcharging_voltage = (rawStatus >> 24U) & 1U;
	flags->over_precharging_current = (rawStatus >> 25U) & 1U;
	flags->undertemperature_during_charge = (rawStatus >> 26U) & 1U;
	flags->undertemperature_during_discharge = (rawStatus >> 27U) & 1U;
	flags->cell_overvoltage_latch = (rawStatus >> 28U) & 1U;
	flags->overcurrent_during_discharge_latch = (rawStatus >> 29U) & 1U;
}

void BQ41Z90_DecodePFAlert(uint32_t rawStatus, BQ41Z90_PFAlertFlags_t *flags)
{
	if (flags == NULL)
	{
		return;
	}
	flags->vss_failure = (rawStatus >> 30U) & 1U;
	flags->voltage_reference_failure = (rawStatus >> 29U) & 1U;
	flags->thermistor_failure = (rawStatus >> 28U) & 1U;
	flags->tmp468_comm_failure = (rawStatus >> 27) & 1U;
	flags->second_level_protector_failure = (rawStatus >> 22U) & 1U;
	flags->afe_communication_failure = (rawStatus >> 21U) & 1U;
	flags->afe_register_failure = (rawStatus >> 20U) & 1U;
	flags->chemical_fuse_failure = (rawStatus >> 19U) & 1U;
	flags->overcurrent_during_discharge = (rawStatus >> 18U) & 1U;
	flags->discharge_fet_failure = (rawStatus >> 17U) & 1U;
	flags->charge_fet_failure = (rawStatus >> 16U) & 1U;
	flags->short_circuit_during_discharge = (rawStatus >> 15U) & 1U;
	flags->afe_overcurrent_during_charge = (rawStatus >> 14U) & 1U;
	flags->afe_overcurrent_during_discharge = (rawStatus >> 13U) & 1U;
	flags->voltage_imbalance_pack_active = (rawStatus >> 12U) & 1U;
	flags->voltage_imbalance_pack_at_rest = (rawStatus >> 11U) & 1U;
	flags->capacity_degradation = (rawStatus >> 10U) & 1U;
	flags->impedance_failure = (rawStatus >> 9U) & 1U;
	flags->cell_balancing_failure = (rawStatus >> 8U) & 1U;
	flags->qmax_imbalance_failure = (rawStatus >> 7U) & 1U;
	flags->safety_overtemperature_fet = (rawStatus >> 6U) & 1U;
	flags->cell_overvoltage_latch = (rawStatus >> 5U) & 1U;
	flags->safety_overtemperature_cell = (rawStatus >> 4U) & 1U;
	flags->safety_overcurrent_discharge = (rawStatus >> 3U) & 1U;
	flags->safety_overcurrent_charge = (rawStatus >> 2U) & 1U;
	flags->safety_cell_overvoltage = (rawStatus >> 1U) & 1U;
	flags->safety_cell_undervoltage = (rawStatus >> 0U) & 1U;
}

void BQ41Z90_DecodePFStatus(uint32_t rawStatus, BQ41Z90_PFStatusFlags_t *flags)
{
	if(flags == NULL)
	{
		return;
	}
	flags->vss_failure = (rawStatus >> 30U) & 1U;
	flags->voltage_reference_failure = (rawStatus >> 29U) & 1U;
	flags->thermistor_failure = (rawStatus >> 28U) & 1U;
	flags->tmp468_communication_failure = (rawStatus >> 27U) & 1U;
	flags->data_flash_wearout_failure = (rawStatus >> 26U) & 1U;
	flags->manual_permanent_failure = (rawStatus >> 25U) & 1U;
	flags->ntc_failure = (rawStatus >> 23U) & 1U;
	flags->second_level_protector_failure = (rawStatus >> 22U) & 1U;
	flags->afe_communication_failure = (rawStatus >> 21U) & 1U;
	flags->afe_register_failure = (rawStatus >> 20U) & 1U;
	flags->chemical_fuse_failure = (rawStatus >> 19U) & 1U;
	flags->overcurrent_during_discharge = (rawStatus >> 18U) & 1U;
	flags->discharge_fet_failure = (rawStatus >> 17U) & 1U;
	flags->charge_fet_failure = (rawStatus >> 16U) & 1U;
	flags->short_circuit_during_discharge = (rawStatus >> 15U) & 1U;
	flags->afe_overcurrent_during_charge = (rawStatus >> 14U) & 1U;
	flags->afe_overcurrent_during_discharge = (rawStatus >> 13U) & 1U;
	flags->voltage_imbalance_pack_active = (rawStatus >> 12U) & 1U;
	flags->voltage_imbalance_pack_at_rest = (rawStatus >> 11U) & 1U;
	flags->capacity_degradation_failure = (rawStatus >> 10U) & 1U;
	flags->impedance_failure = (rawStatus >> 9U) & 1U;
	flags->cell_balancing_failure = (rawStatus >> 8U) & 1U;
	flags->qmax_imbalance_failure = (rawStatus >> 7U) & 1U;
	flags->safety_overtemperature_fet_failure = (rawStatus >> 6U) & 1U;
	flags->cell_overvoltage_latch = (rawStatus >> 5U) & 1U;
	flags->safety_overtemperature_cell_failure = (rawStatus >> 4U) & 1U;
	flags->safety_overcurrent_discharge_failure = (rawStatus >> 3U) & 1U;
	flags->safety_overcurrent_charge_failure = (rawStatus >> 2U) & 1U;
	flags->safety_cell_overvoltage_failure = (rawStatus >> 1U) & 1U;
	flags->safety_cell_undervoltage_failure = (rawStatus >> 0U) & 1U;
}


void BQ41Z90_DecodeOperationStatus(uint32_t rawStatus,BQ41Z90_OperationStatusFlags_t *flags)
{
    if (flags == NULL)
    {
        return;
    }
    flags->io_based_shutdown                 = (rawStatus >> 31U) & 1U;
    flags->power_saving_shutdown             = (rawStatus >> 30U) & 1U;
    flags->system_disconnect                 = (rawStatus >> 29U) & 1U;
    flags->cell_balancing_status             = (rawStatus >> 28U) & 1U;
    flags->coulomb_counter_sleep_measurement = (rawStatus >> 27U) & 1U;
    flags->storage_mode                      = (rawStatus >> 26U) & 1U;
    flags->automatic_coulomb_counter_calibration_low_bus = (rawStatus >> 25U) & 1U;
    flags->initialization_after_reset        = (rawStatus >> 24U) & 1U;
    flags->sleep_mode_command                = (rawStatus >> 23U) & 1U;
    flags->smbus_400khz_mode                 = (rawStatus >> 22U) & 1U;
    flags->calibration_offset_data_available = (rawStatus >> 21U) & 1U;
    flags->calibration_data_available        = (rawStatus >> 20U) & 1U;
    flags->automatic_coulomb_counter_offset_calibration = (rawStatus >> 19U) & 1U;
    flags->authentication_in_progress        = (rawStatus >> 18U) & 1U;
    flags->led_display_on                    = (rawStatus >> 17U) & 1U;
    flags->shutdown_command_active           = (rawStatus >> 16U) & 1U;
    flags->sleep_conditions_met              = (rawStatus >> 15U) & 1U;
    flags->charging_disabled                 = (rawStatus >> 14U) & 1U;
    flags->discharging_disabled              = (rawStatus >> 13U) & 1U;
    flags->permanent_failure_mode_status     = (rawStatus >> 12U) & 1U;
    flags->safety_status_active              = (rawStatus >> 11U) & 1U;
    flags->low_battery_stack_voltage_shutdown = (rawStatus >> 10U) & 1U;
    flags->security_mode = (rawStatus >> 8U) & 0x03U;
    flags->battery_trip_point_interrupt      = (rawStatus >> 7U) & 1U;
    flags->emergency_fet_shutdown            = (rawStatus >> 6U) & 1U;
    flags->fuse_status                      = (rawStatus >> 5U) & 1U;
    flags->accumulated_charge_threshold      = (rawStatus >> 4U) & 1U;
    flags->precharge_fet_status              = (rawStatus >> 3U) & 1U;
    flags->charge_fet_status                 = (rawStatus >> 2U) & 1U;
    flags->discharge_fet_status              = (rawStatus >> 1U) & 1U;
    flags->system_present_low                = (rawStatus >> 0U) & 1U;
}


/* ---------------------------------------------------------
 * Decode Temperature Range
 * --------------------------------------------------------- */

void BQ41Z90_DecodeTemperatureRange(uint8_t rawStatus, BQ41Z90_TemperatureRangeFlags_t *flags)
{
	if (flags == NULL)
	{
		return;
	}
	flags->under_temperature = (uint8_t) ((rawStatus >> 0U) & 0x01U);
	flags->low_temperature = (uint8_t) ((rawStatus >> 1U) & 0x01U);
	flags->standard_temperature_low = (uint8_t) ((rawStatus >> 2U) & 0x01U);
	flags->recommended_temperature = (uint8_t) ((rawStatus >> 3U) & 0x01U);
	flags->standard_temperature_high = (uint8_t) ((rawStatus >> 4U) & 0x01U);
	flags->high_temperature = (uint8_t) ((rawStatus >> 5U) & 0x01U);
	flags->over_temperature = (uint8_t) ((rawStatus >> 6U) & 0x01U);
}

/* ---------------------------------------------------------
 * Decode Charging Status
 * 16-bit application field: TRM bits 8-23
 * --------------------------------------------------------- */

void BQ41Z90_DecodeChargingFlags(uint16_t rawStatus, BQ41Z90_ChargingStatusFlags_t *flags)
{
	if (flags == NULL)
	{
		return;
	}
	/* Original TRM bits 8-15 */
	flags->precharge_voltage_region = (uint8_t) ((rawStatus >> 0U) & 0x01U);
	flags->low_voltage_region = (uint8_t) ((rawStatus >> 1U) & 0x01U);
	flags->medium_voltage_region = (uint8_t) ((rawStatus >> 2U) & 0x01U);
	flags->high_voltage_region = (uint8_t) ((rawStatus >> 3U) & 0x01U);
	flags->charge_inhibit = (uint8_t) ((rawStatus >> 4U) & 0x01U);
	flags->suspend_charge = (uint8_t) ((rawStatus >> 5U) & 0x01U);
	flags->maintenance_charge = (uint8_t) ((rawStatus >> 6U) & 0x01U);
	flags->charge_termination = (uint8_t) ((rawStatus >> 7U) & 0x01U);
	/* Original TRM bits 16-23 */
	flags->charging_current_rate_of_change = (uint8_t) ((rawStatus >> 8U) & 0x01U);
	flags->charging_voltage_rate_of_change = (uint8_t) ((rawStatus >> 9U) & 0x01U);
	flags->charging_loss_compensation = (uint8_t) ((rawStatus >> 10U) & 0x01U);
	flags->elevated_rsoc_mode = (uint8_t) ((rawStatus >> 11U) & 0x01U);
	flags->near_charge_termination = (uint8_t) ((rawStatus >> 12U) & 0x01U);
	flags->elevated_rsoc_temperature_mode = (uint8_t) ((rawStatus >> 13U) & 0x01U);
	flags->degradation_mode = (uint8_t) ((rawStatus >> 14U) & 0x03U);
}

/* ---------------------------------------------------------
 * Decode Complete Charging Response
 * --------------------------------------------------------- */
uint8_t BQ41Z90_DecodeChargingResponse(const uint8_t *data, uint16_t length, BQ41Z90_ChargingData_t *decodedData)
{
	if ((data == NULL) || (decodedData == NULL) || (length < 7))	// Hardcoded as of now
	{
		return 0U;
	}
	/* Validate ManufacturerAccess command echo */
	if ((data[0] != 0x55U) || (data[1] != 0x00U))
	{
		return 0U;
	}

	memset(decodedData, 0, sizeof(*decodedData));

	/* Byte 2: Temperature Range */

	decodedData->temperatureRangeRaw = data[2];

	/* Bytes 3-4: Charging Status */
	decodedData->chargingStatusRaw = (uint16_t) data[3] | ((uint16_t) data[4] << 8U);

	/* Bytes 5-6: Preserve additional response bytes */
	decodedData->additionalResponseBytes[0] = data[5];
	decodedData->additionalResponseBytes[1] = data[6];

	/* Decode individual flags */
	BQ41Z90_DecodeTemperatureRange(decodedData->temperatureRangeRaw, &decodedData->temperature);
	BQ41Z90_DecodeChargingFlags(decodedData->chargingStatusRaw, &decodedData->charging);

	return 1U;
}


void BQ41Z90_DecodeGaugingStatus(uint16_t rawStatus, BQ41Z90_GaugingStatusFlags_t *flags)
{
	if (flags == NULL)
	{
		return;
	}
	flags->very_low_battery_warning = (rawStatus >> 8U) & 1U;
	flags->condition_flag = (rawStatus >> 7U) & 1U;
	flags->discharge_relax_state = (rawStatus >> 6U) & 1U;
	flags->end_of_discharge_voltage_reached = (rawStatus >> 5U) & 1U;
	flags->cell_balancing_allowed = (rawStatus >> 4U) & 1U;
	flags->terminate_charge = (rawStatus >> 3U) & 1U;
	flags->terminate_discharge = (rawStatus >> 2U) & 1U;
	flags->fully_charged = (rawStatus >> 1U) & 1U;
	flags->fully_discharged = rawStatus & 1U;

}

void BQ41Z90_DecodeITStatus(uint16_t rawStatus, BQ41Z90_ITStatusFlags_t *flags)
{
	if (flags == NULL)
	{
		return;
	}
	flags->open_circuit_voltage_flat_region = (rawStatus >> 12U) & 1U;
	flags->load_mode = (rawStatus >> 11U) & 1U;
	flags->resistance_update_toggle = (rawStatus >> 10U) & 1U;
	flags->qmax_update_toggle = (rawStatus >> 9U) & 1U;
	flags->discharge_qualified_for_learning = (rawStatus >> 8U) & 1U;
	flags->negative_scale_factor_mode = (rawStatus >> 7U) & 1U;
	flags->open_circuit_voltage_prediction = (rawStatus >> 6U) & 1U;
	flags->sleep_mode_qmax_update = (rawStatus >> 5U) & 1U;
	flags->dynamic_ztrack_gauging_enabled = (rawStatus >> 4U) & 1U;
	flags->voltage_ok_for_qmax_update = (rawStatus >> 3U) & 1U;
	flags->resistance_updates_disabled = (rawStatus >> 2U) & 1U;
	flags->rest_ocv_reading_taken = (rawStatus & 1U);
}

uint8_t BQ41Z90_DecodeGaugingResponse(const uint8_t *data, uint16_t length, BQ41Z90_GaugingData_t *decodedData)
{

    if ((data == NULL) || (decodedData == NULL) || (length != 8U))
    {
        return 0U;
    }

    /* Validate ManufacturerAccess command echo */
    if ((data[0] != 0x56U) || (data[1] != 0x00U))
    {
        return 0U;
    }

    memset(decodedData, 0, sizeof(*decodedData));

    /*
     * Bytes 2-5:
     * 32-bit status data, little-endian.
     */
    decodedData->gaugingstatusRaw = ((uint16_t)data[2] | ((uint16_t)data[5] << 8U));
    decodedData->itstatusRaw = ((uint16_t)data[3] | ((uint16_t)data[4] << 8U));

    decodedData->additionalResponseBytes[0] = (uint8_t)data[6];
    decodedData->additionalResponseBytes[1] = (uint8_t)data[7];

    /* Gauging Status */
    BQ41Z90_DecodeGaugingStatus(decodedData->gaugingstatusRaw, &decodedData->gauging);
    /* IT Status */
    BQ41Z90_DecodeITStatus(decodedData->itstatusRaw, &decodedData->it);

    return 1U;
}

void BQ41Z90_DecodeManufacturingStatus(uint16_t rawStatus, BQ41Z90_ManufacturingFlags_t *flags)
{
	if (flags == NULL)
	{
		return;
	}
	flags->calibration_mode_enabled = (uint8_t) ((rawStatus >> 15U) & 0x01U);
	flags->lifetime_speed_up_mode_enabled = (uint8_t) ((rawStatus >> 14U) & 0x01U);
	flags->pre_discharge_fet_test_enabled = (uint8_t) ((rawStatus >> 12U) & 0x01U);
	flags->automatic_charge_enabled = (uint8_t) ((rawStatus >> 11U) & 0x01U);
	flags->automatic_discharge_enabled = (uint8_t) ((rawStatus >> 10U) & 0x01U);
	flags->led_display_enabled = (uint8_t) ((rawStatus >> 9U) & 0x01U);
	flags->fuse_action_enabled = (uint8_t) ((rawStatus >> 8U) & 0x01U);
	flags->black_box_recorder_enabled = (uint8_t) ((rawStatus >> 7U) & 0x01U);
	flags->permanent_failure_enabled = (uint8_t) ((rawStatus >> 6U) & 0x01U);
	flags->lifetime_data_collection_enabled = (uint8_t) ((rawStatus >> 5U) & 0x01U);
	flags->all_fet_actions_enabled = (uint8_t) ((rawStatus >> 4U) & 0x01U);
	flags->gas_gauging_enabled = (uint8_t) ((rawStatus >> 3U) & 0x01U);
	flags->discharge_fet_test_enabled = (uint8_t) ((rawStatus >> 2U) & 0x01U);
	flags->charge_fet_test_enabled = (uint8_t) ((rawStatus >> 1U) & 0x01U);
	flags->precharge_fet_test_enabled = (uint8_t) (rawStatus & 0x01U);
}

