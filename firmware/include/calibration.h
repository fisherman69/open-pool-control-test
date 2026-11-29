// Copyright (c) 2026 Paul Thompson
// SPDX-License-Identifier: MIT

#pragma once

#include "sensors.h"

namespace pool {

// Sessions are not implemented. Every method returns false and stores nothing.
// A later pH routine should record two buffers and the buffer temperature,
// and should refuse a slope that is physically implausible. See
// docs/WATER_CHEMISTRY.md. Do not invent a stored pH of 7.4.
class Calibration {
 public:
  void begin();
  bool start(Channel channel);
  bool capture_point(Channel channel, float known_value);
  bool commit(Channel channel);
};

}  // namespace pool
