#include "../packages/p1-rate.h"
#include <cassert>
#include <limits>

using namespace wp1_rate;

int main() {
  const auto power = Field::dsmr_electricity_currently_delivered;
  const auto gas = Field::dsmr_extra_device_delivered;
  const auto gas_be = Field::dsmr_gas_delivered_be;
  assert(std::isnan(latest(power)));
  assert(sample(power, 5, 0) == 5);
  assert(sample(power, 6, 998) == 6);
  interval_ms = 2000;
  assert(!sample(power, 7, 1000));
  assert(latest(power) == 7);
  assert(sample(gas, 12, 1000) == 12);
  assert(sample(gas_be, 15, 1000) == 15);
  assert(!sample(gas, 13, 1100));
  assert(latest(gas) == 13 && latest(gas_be) == 15);
  assert(!sample(power, NAN, 2000));
  assert(std::isnan(latest(power)));
  assert(sample(power, 8, 2998) == 8);
  interval_ms = 1000;
  assert(sample(power, 10, 3000) == 10);
  interval_ms = 30000;
  const uint32_t near_wrap = std::numeric_limits<uint32_t>::max() - 3;
  const auto voltage = Field::dsmr_phase_voltage_l1;
  assert(sample(voltage, 230, near_wrap) == 230);
  assert(!sample(voltage, 231, 100));
  assert(sample(voltage, 232, 30000) == 232);
}
