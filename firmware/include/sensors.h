// Copyright (c) 2026 Paul Thompson
// SPDX-License-Identifier: MIT

#pragma once

namespace pool {

enum class Channel {
  Ph = 0,
  Orp,
  Temperature,
  Tds,
  Salinity,
  Flow,
  Pressure,
  Count
};

// A sample is a measurement only when valid is true.
// value is non-finite otherwise so a missed check is not a fake zero pH.
struct Sample {
  Channel channel;
  float value;
  const char* unit;
  bool valid;
  const char* quality;
};

const char* channel_name(Channel channel);
const char* channel_unit(Channel channel);

class SensorHub {
 public:
  void begin();
  // TODO: read a real front end. Must keep valid false until a calibration
  // exists and the conversion has been checked against a test kit.
  Sample read(Channel channel) const;
};

}  // namespace pool
