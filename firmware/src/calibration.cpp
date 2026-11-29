// Copyright (c) 2026 Paul Thompson
// SPDX-License-Identifier: MIT

#include "calibration.h"

#include <Arduino.h>

namespace pool {

void Calibration::begin() {
  Serial.println(
      "Calibration: inactive. start, capture, and commit all refuse.");
}

bool Calibration::start(Channel channel) {
  (void)channel;
  // TODO: open an in-memory session per channel. pH wants two points.
  // Temperature wants a single offset. ORP wants the probe maker's check
  // solution, not a conversion to ppm.
  return false;
}

bool Calibration::capture_point(Channel channel, float known_value) {
  (void)channel;
  (void)known_value;
  // TODO: record the known buffer value and the buffer temperature. Do not
  // treat `known_value` as a live pool reading.
  return false;
}

bool Calibration::commit(Channel channel) {
  (void)channel;
  // TODO: compute a slope and offset, reject an implausible slope, and only
  // then write persistent storage. There is no storage yet, so commit fails.
  return false;
}

}  // namespace pool
