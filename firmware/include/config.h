// Copyright (c) 2026 Paul Thompson
// SPDX-License-Identifier: MIT
//
// Placeholder configuration. Not a wiring diagram.

#pragma once

namespace pool {
namespace config {

// Set to 1 only to drive an LED on a USB-powered bench.
// Shipping default is off. This flag is not permission to switch mains,
// a pump, a heater, or lights. See docs/SAFETY.md.
#ifndef POOL_ENABLE_BENCH_GPIO
#define POOL_ENABLE_BENCH_GPIO 0
#endif

constexpr const char* kFirmwareName = "Open Pool Control";
constexpr const char* kStatusLine = "Early stage, not yet functional.";
constexpr const char* kApiDraft = "v1-draft";

// Example GPIO numbers for an ESP32 dev module (Arduino "esp32dev").
// Confirm them against the board you actually have before any wire is
// attached. The skeleton does not call pinMode while the bench flag is 0.
// ADC1 pins on this module can read a prepared voltage. They are not a
// pH front end. A glass electrode needs its own high-impedance circuit.

constexpr int kPinRelayPump = 25;
constexpr int kPinRelayHeater = 26;
constexpr int kPinRelayLights = 27;

constexpr int kPinAdcPh = 34;
constexpr int kPinAdcOrp = 35;
constexpr int kPinAdcPressure = 32;
constexpr int kPinAdcTds = 33;
constexpr int kPinFlowPulse = 16;
constexpr int kPinTemperature = 4;

}  // namespace config
}  // namespace pool
