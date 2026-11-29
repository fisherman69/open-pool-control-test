// Copyright (c) 2026 Paul Thompson
// SPDX-License-Identifier: MIT
//
// Early-stage skeleton. Not a pool controller.
// Do not wire this to mains, a pump, a heater, lights, a chlorinator,
// a dosing pump, or pool water. See docs/SAFETY.md.

#include <Arduino.h>

#include "alerts.h"
#include "api.h"
#include "calibration.h"
#include "config.h"
#include "scheduler.h"
#include "sensors.h"

static pool::SensorHub g_sensors;
static pool::Scheduler g_scheduler;
static pool::Calibration g_calibration;
static pool::AlertPolicy g_alerts;
static pool::RestApi g_api;

void setup() {
  Serial.begin(115200);
  delay(200);
  Serial.println();
  Serial.println(pool::config::kFirmwareName);
  Serial.print("Status: ");
  Serial.println(pool::config::kStatusLine);
  Serial.println(
      "Outputs stay off. Networking stays down. This build is not functional.");

  g_scheduler.begin();
  g_sensors.begin();
  g_calibration.begin();
  g_alerts.begin();
  g_api.begin();
}

void loop() {
  // TODO: replace 0,0 with a trusted clock. A stub clock must not enable
  // schedules. tick() ignores the numbers and forces every load off.
  g_scheduler.tick(/*hour=*/0, /*minute=*/0);

  // TODO: walk every channel once a driver exists. Temperature is the first
  // bench target in docs/ROADMAP.md. The sample below is always invalid.
  const pool::Sample sample = g_sensors.read(pool::Channel::Temperature);
  g_alerts.consider(sample);

  delay(1000);
}
