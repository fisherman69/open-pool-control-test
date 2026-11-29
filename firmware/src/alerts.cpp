// Copyright (c) 2026 Paul Thompson
// SPDX-License-Identifier: MIT

#include "alerts.h"

#include <Arduino.h>

namespace pool {

void AlertPolicy::begin() {
  Serial.println(
      "Alerts: not implemented. No limits are loaded. Nothing will be sent.");
}

void AlertPolicy::consider(const Sample& sample) {
  (void)sample;
  // TODO: when the operator has set a low and a high limit, and the sample
  // is valid, record a local alert. Do not dose, and do not turn equipment
  // on from this function. Invalid samples are not zero readings and must
  // not trip a numeric comparison.
}

}  // namespace pool
