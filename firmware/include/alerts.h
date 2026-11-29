// Copyright (c) 2026 Paul Thompson
// SPDX-License-Identifier: MIT

#pragma once

#include "sensors.h"

namespace pool {

// Alert limits are not factory "safe" setpoints. Nothing is delivered.
class AlertPolicy {
 public:
  void begin();
  void consider(const Sample& sample);
};

}  // namespace pool
