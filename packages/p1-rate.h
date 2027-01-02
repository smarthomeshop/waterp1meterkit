#pragma once
#include <cmath>
#include <cstdint>
#include <optional>

namespace wp1_rate {
enum class Field : uint8_t {
  dsmr_electricity_delivered_1,
  dsmr_electricity_returned_1,
  dsmr_electricity_delivered_2,
  dsmr_electricity_returned_2,
  dsmr_electricity_currently_delivered,
  dsmr_electricity_currently_returned,
  dsmr_phase_voltage_l1,
  dsmr_phase_voltage_l2,
  dsmr_phase_voltage_l3,
  dsmr_phase_power_current_l1,
  dsmr_phase_power_current_l2,
  dsmr_phase_power_current_l3,
  dsmr_phase_currently_delivered_l1,
  dsmr_phase_currently_delivered_l2,
  dsmr_phase_currently_delivered_l3,
  dsmr_phase_currently_returned_l1,
  dsmr_phase_currently_returned_l2,
  dsmr_phase_currently_returned_l3,
  dsmr_extra_device_delivered,
  dsmr_electricity_failures,
  dsmr_electricity_long_failures,
  dsmr_electricity_sags_l1,
  dsmr_electricity_sags_l2,
  dsmr_electricity_sags_l3,
  dsmr_electricity_swells_l1,
  dsmr_electricity_swells_l2,
  dsmr_electricity_swells_l3,
  dsmr_gas_device_type,
  dsmr_gas_valve_position,
  dsmr_gas_delivered_be,
  dsmr_water_device_type,
  dsmr_water_valve_position,
  dsmr_water_delivered,
  dsmr_active_energy_import_current_average_demand,
  dsmr_active_energy_import_maximum_demand_running_month,
  dsmr_active_energy_import_maximum_demand_last_13_months,
  dsmr_energy_delivered_lux,
  dsmr_energy_returned_lux,
  count
};

struct Reading {
  float latest{NAN};
  uint32_t last_sent{0};
  bool sent{false};
};

inline Reading readings[static_cast<unsigned>(Field::count)];
inline uint32_t interval_ms{1000};

inline float latest(Field field) {
  return readings[static_cast<unsigned>(field)].latest;
}

// Called after the existing gas filters. Cloud reads the safe value even
// between Home Assistant publications.
inline std::optional<float> sample(Field field, float value, uint32_t now) {
  auto &reading = readings[static_cast<unsigned>(field)];
  reading.latest = value;
  if (!std::isfinite(value))
    return {};
  if (reading.sent && interval_ms > 1000 && now - reading.last_sent < interval_ms)
    return {};
  reading.sent = true;
  reading.last_sent = now;
  return value;
}
}  // namespace wp1_rate
