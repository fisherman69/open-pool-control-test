// Copyright (c) 2026 Paul Thompson
// SPDX-License-Identifier: MIT

#include "sensors.h"

#include <Arduino.h>

#include <cmath>

namespace pool {

const char* channel_name(Channel channel) {
  switch (channel) {
    case Channel::Ph:
      return "ph";
    case Channel::Orp:
      return "orp";
    case Channel::Temperature:
      return "temperature";
    case Channel::Tds:
      return "tds";
    case Channel::Salinity:
      return "salinity";
    case Channel::Flow:
      return "flow";
    case Channel::Pressure:
      return "pressure";
    case Channel::Count:
      break;
  }
  return "unknown";
}

const char* channel_unit(Channel channel) {
  switch (channel) {
    case Channel::Ph:
      return "pH";
    case Channel::Orp:
      return "mV";
    case Channel::Temperature:
      return "C";
    case Channel::Tds:
      return "ppm";
    case Channel::Salinity:
      return "ppm";
    case Channel::Flow:
      return "L/min";
    case Channel::Pressure:
      return "kPa";
    case Channel::Count:
      break;
  }
  return "";
}

void SensorHub::begin() {
  Serial.println("Sensor hub: no drivers. Every channel will report invalid.");
  // TODO: bring up the temperature sensor first, on the bench, with no pool
  // water. pH and ORP wait on a high-impedance, isolated front end that this
  // tree does not contain. TDS, salinity, flow, and pressure stay optional.
}

Sample SensorHub::read(Channel channel) const {
  Sample sample;
  sample.channel = channel;
  sample.value = NAN;
  sample.unit = channel_unit(channel);
  sample.valid = false;
  sample.quality = "not_implemented";
  return sample;
}

}  // namespace pool
