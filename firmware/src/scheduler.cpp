// Copyright (c) 2026 Paul Thompson
// SPDX-License-Identifier: MIT

#include "scheduler.h"

#include "config.h"

#include <Arduino.h>

namespace pool {

const char* load_name(Load load) {
  switch (load) {
    case Load::Pump:
      return "pump";
    case Load::Heater:
      return "heater";
    case Load::Lights:
      return "lights";
    case Load::Count:
      break;
  }
  return "unknown";
}

#if POOL_ENABLE_BENCH_GPIO
namespace {

int pin_for(Load load) {
  switch (load) {
    case Load::Pump:
      return config::kPinRelayPump;
    case Load::Heater:
      return config::kPinRelayHeater;
    case Load::Lights:
      return config::kPinRelayLights;
    case Load::Count:
      break;
  }
  return -1;
}

}  // namespace
#endif

void Scheduler::begin() {
  pins_ready_ = false;
  force_off();
  Serial.println(
      "Scheduler: all loads forced off. No schedule is stored.");
#if POOL_ENABLE_BENCH_GPIO
  // Bench LED only. Mains, pumps, heaters, and pool lights stay unwired.
  for (int index = 0; index < static_cast<int>(Load::Count); ++index) {
    const int pin = pin_for(static_cast<Load>(index));
    if (pin < 0) {
      continue;
    }
    digitalWrite(pin, LOW);
    pinMode(pin, OUTPUT);
    digitalWrite(pin, LOW);
  }
  pins_ready_ = true;
  Serial.println("Scheduler: bench GPIO enabled. Drive an LED only.");
#else
  Serial.println(
      "Scheduler: GPIO left untouched (POOL_ENABLE_BENCH_GPIO is 0).");
#endif
  write_outputs();
}

bool Scheduler::add(const ScheduleEntry& entry) {
  (void)entry;
  // TODO: validate start/end, reject an enabled entry when the clock is not
  // trusted, and store the rest. Refusing is the whole implementation today.
  return false;
}

void Scheduler::tick(int hour, int minute) {
  (void)hour;
  (void)minute;
  // TODO: compare stored entries to a trusted clock. Until that exists,
  // every call clears the commanded state.
  force_off();
  write_outputs();
}

bool Scheduler::commanded_on(Load load) const {
  const int index = static_cast<int>(load);
  if (index < 0 || index >= static_cast<int>(Load::Count)) {
    return false;
  }
  return commanded_on_[index];
}

void Scheduler::force_off() {
  for (bool& on : commanded_on_) {
    on = false;
  }
}

void Scheduler::write_outputs() {
  if (!pins_ready_) {
    return;
  }
#if POOL_ENABLE_BENCH_GPIO
  for (int index = 0; index < static_cast<int>(Load::Count); ++index) {
    const int pin = pin_for(static_cast<Load>(index));
    if (pin < 0) {
      continue;
    }
    digitalWrite(pin, commanded_on_[index] ? HIGH : LOW);
  }
#endif
}

}  // namespace pool
