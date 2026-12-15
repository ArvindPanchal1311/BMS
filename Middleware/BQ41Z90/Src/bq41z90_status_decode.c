/*
 * bq41z90_status_decode.c
 *
 *  Created on: 14-Dec-2026
 *      Author: Arvind
 */

#include "bq41z90_status_decode.h"
#include  <stdio.h>
#include <string.h>

void BQ41Z90_STATUS_Decode(const uint32_t raw[7],
                           uint16_t manufacturingStatus,
                           BQ41Z90_StatusDecoded_t *d)
{
    if ((raw == 0) || (d == 0))
    {
        return;
    }

    /* Raw order: SafetyAlert, SafetyStatus, PFAlert, PFStatus,
       OperationStatus, ChargingStatus, GaugingStatus. */

    d->safetyAlert = raw[0] &
        (DEC_SA_OCDL | DEC_SA_COVL | DEC_SA_UTD | DEC_SA_UTC |
         DEC_SA_PCHGC | DEC_SA_CHGV | DEC_SA_CHGC | DEC_SA_OC |
         DEC_SA_CTOS | DEC_SA_PTOS | DEC_SA_OTF | DEC_SA_DCOT |
         DEC_SA_CUVC | DEC_SA_OTD | DEC_SA_OTC | DEC_SA_ASCDL |
         DEC_SA_ASCCL | DEC_SA_AOCDL | DEC_SA_AOCD | DEC_SA_OCD2 |
         DEC_SA_OCD1 | DEC_SA_OCC2 | DEC_SA_OCC1 | DEC_SA_COV | DEC_SA_CUV);

    d->safetyStatus = raw[1] &
        (DEC_SS_OCDL | DEC_SS_COVL | DEC_SS_UTD | DEC_SS_UTC |
         DEC_SS_PCHGC | DEC_SS_CHGV | DEC_SS_CHGC | DEC_SS_OC |
         DEC_SS_CTO | DEC_SS_PTO | DEC_SS_HWDF | DEC_SS_OTF |
         DEC_SS_CUVC | DEC_SS_OTD | DEC_SS_OTC | DEC_SS_ASCDL |
         DEC_SS_ASCD | DEC_SS_AOCCL | DEC_SS_AOCC | DEC_SS_AOCDL |
         DEC_SS_AOCD | DEC_SS_OCD2 | DEC_SS_OCD1 | DEC_SS_OCC2 |
         DEC_SS_OCC1 | DEC_SS_COV | DEC_SS_CUV);

    d->pfAlert = raw[2] &
        (DEC_PFA_VSS | DEC_PFA_VREF | DEC_PFA_TS | DEC_PFA_2LVL |
         DEC_PFA_AFEC | DEC_PFA_AFER | DEC_PFA_FUSE | DEC_PFA_OCDL |
         DEC_PFA_DFETF | DEC_PFA_CFETF | DEC_PFA_ASCDL | DEC_PFA_AOCCL |
         DEC_PFA_AOCDL | DEC_PFA_VIMA | DEC_PFA_VIMR | DEC_PFA_CD |
         DEC_PFA_IMP | DEC_PFA_CB | DEC_PFA_QIM | DEC_PFA_SOTF |
         DEC_PFA_COVL | DEC_PFA_SOT | DEC_PFA_SOCD | DEC_PFA_SOCC |
         DEC_PFA_SOV | DEC_PFA_SUV);

    d->pfStatus = raw[3] &
        (DEC_PFS_VSS | DEC_PFS_VREF | DEC_PFS_TS | DEC_PFS_TMPC |
         DEC_PFS_DFW | DEC_PFS_PFFORCE | DEC_PFS_NTC | DEC_PFS_2LVL |
         DEC_PFS_AFEC | DEC_PFS_AFER | DEC_PFS_FUSE | DEC_PFS_OCDL |
         DEC_PFS_DFETF | DEC_PFS_CFETF | DEC_PFS_ASCDL | DEC_PFS_AOCCL |
         DEC_PFS_AOCDL | DEC_PFS_VIMA | DEC_PFS_VIMR | DEC_PFS_CD |
         DEC_PFS_IMP | DEC_PFS_CB | DEC_PFS_QIM | DEC_PFS_SOTF |
         DEC_PFS_COVL | DEC_PFS_SOT | DEC_PFS_SOCD | DEC_PFS_SOCC |
         DEC_PFS_SOV | DEC_PFS_SUV);

    /* Operation Status has no reserved bits in the TRM bit layout. */
    d->operationStatus = raw[4];
    d->securityMode = (uint8_t)((raw[4] >> 8U) & 0x03U);

    d->chargingStatus = raw[5] &
        (DEC_CHG_DEG_MASK | DEC_CHG_ERETM | DEC_CHG_ERM | DEC_CHG_NCT |
         DEC_CHG_CCC | DEC_CHG_CVR | DEC_CHG_CCR | DEC_CHG_VCT |
         DEC_CHG_MCHG | DEC_CHG_SU | DEC_CHG_IN | DEC_CHG_HV |
         DEC_CHG_MV | DEC_CHG_LV | DEC_CHG_PV | DEC_CHG_OT |
         DEC_CHG_HT | DEC_CHG_STH | DEC_CHG_RT | DEC_CHG_STL |
         DEC_CHG_LT | DEC_CHG_UT);
    d->degradationMode = (uint8_t)((raw[5] >> 22U) & 0x03U);

    d->gaugingStatus = raw[6] &
        (DEC_GS_VLB | DEC_GS_OCVFR | DEC_GS_LDMD | DEC_GS_RX |
         DEC_GS_QMAX | DEC_GS_VDQ | DEC_GS_NSFM | DEC_GS_OCVPRED |
         DEC_GS_SLPQMAX | DEC_GS_QEN | DEC_GS_VOK | DEC_GS_R_DIS |
         DEC_GS_REST | DEC_GS_CF | DEC_GS_DSG | DEC_GS_EDV |
         DEC_GS_BAL_EN | DEC_GS_TC | DEC_GS_TD | DEC_GS_FC | DEC_GS_FD);

    d->manufacturingStatus = manufacturingStatus &
        (DEC_MS_CAL_EN | DEC_MS_LT_TEST | DEC_MS_LED_EN | DEC_MS_FUSE_EN |
         DEC_MS_BBR_EN | DEC_MS_PF_EN | DEC_MS_LF_EN | DEC_MS_FET_EN |
         DEC_MS_GAUGE_EN | DEC_MS_DSG_EN | DEC_MS_CHG_EN | DEC_MS_PCHG_EN);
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

void BQ41Z90_DecodeSafetyStatus(uint32_t rawStatus,BQ41Z90_SafetyFlags_t *flags)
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
	flags->tmp468_comm_failure = (rawStatus >> 17) & 1U;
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


void BQ41Z90_DecodeGaugingStatus(uint32_t rawStatus,BQ41Z90_GaugingData_t *data)
{
	if (data == NULL)
	{
		return;
	}
	/* Gauging Status */
	data->gauging.very_low_battery_warning = (uint8_t) ((rawStatus >> 21U) & 0x01U);
	data->gauging.condition_flag = (uint8_t) ((rawStatus >> 7U) & 0x01U);
	data->gauging.discharge_relax_state = (uint8_t) ((rawStatus >> 6U) & 0x01U);
	data->gauging.end_of_discharge_voltage_reached = (uint8_t) ((rawStatus >> 5U) & 0x01U);
	data->gauging.cell_balancing_allowed = (uint8_t) ((rawStatus >> 4U) & 0x01U);
	data->gauging.terminate_charge = (uint8_t) ((rawStatus >> 3U) & 0x01U);
	data->gauging.terminate_discharge = (uint8_t) ((rawStatus >> 2U) & 0x01U);
	data->gauging.fully_charged = (uint8_t) ((rawStatus >> 1U) & 0x01U);
	data->gauging.fully_discharged = (uint8_t) (rawStatus & 0x01U);
	/* IT Status */
	data->it.open_circuit_voltage_flat_region = (uint8_t) ((rawStatus >> 20U) & 0x01U);
	data->it.load_mode = (uint8_t) ((rawStatus >> 19U) & 0x01U);
	data->it.resistance_update_toggle = (uint8_t) ((rawStatus >> 18U) & 0x01U);
	data->it.qmax_update_toggle = (uint8_t) ((rawStatus >> 17U) & 0x01U);
	data->it.discharge_qualified_for_learning = (uint8_t) ((rawStatus >> 16U) & 0x01U);
	data->it.negative_scale_factor_mode = (uint8_t) ((rawStatus >> 15U) & 0x01U);
	data->it.open_circuit_voltage_prediction = (uint8_t) ((rawStatus >> 14U) & 0x01U);
	data->it.sleep_mode_qmax_update = (uint8_t) ((rawStatus >> 13U) & 0x01U);
	data->it.dynamic_ztrack_gauging_enabled = (uint8_t) ((rawStatus >> 12U) & 0x01U);
	data->it.voltage_ok_for_qmax_update = (uint8_t) ((rawStatus >> 11U) & 0x01U);
	data->it.resistance_updates_disabled = (uint8_t) ((rawStatus >> 10U) & 0x01U);
	data->it.rest_ocv_reading_taken = (uint8_t) ((rawStatus >> 8U) & 0x01U);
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
