// Copyright (c) 2026 Paul Thompson
// SPDX-License-Identifier: MIT

#include "api.h"

#include "config.h"

#include <Arduino.h>

namespace pool {

namespace {

struct Route {
  const char* method;
  const char* path;
  const char* note;
};

// Draft only. docs/API.md is the written contract. No server is bound.
const Route kRoutes[] = {
    {"GET", "/api/v1/health", "would report functional:false"},
    {"GET", "/api/v1/sensors", "would list channels, all invalid today"},
    {"GET", "/api/v1/sensors/{channel}", "one channel; value null"},
    {"GET", "/api/v1/calibration", "no sessions stored"},
    {"POST", "/api/v1/calibration/{channel}/start", "refused until implemented"},
    {"POST", "/api/v1/calibration/{channel}/points", "refused until implemented"},
    {"POST", "/api/v1/calibration/{channel}/commit", "refused until implemented"},
    {"GET", "/api/v1/schedules", "none stored"},
    {"PUT", "/api/v1/schedules/{load}", "refused until a clock and tests exist"},
    {"GET", "/api/v1/outputs", "commanded_on false; feedback none"},
    {"GET", "/api/v1/history", "no log yet; do not answer 200 with []"},
    {"GET", "/api/v1/alerts", "policy not implemented"},
};

}  // namespace

void RestApi::begin() {
  Serial.print("REST API not started (");
  Serial.print(config::kApiDraft);
  Serial.println("). No Wi-Fi and no listening socket.");
  Serial.println("Draft routes:");
  for (const Route& route : kRoutes) {
    Serial.print("  ");
    Serial.print(route.method);
    Serial.print(" ");
    Serial.print(route.path);
    Serial.print(" - ");
    Serial.println(route.note);
  }
  // TODO: bind these routes on a local interface only, after an
  // authentication story exists. Do not add a route that forces a load on.
  // Do not add a dosing route. MQTT topics in docs/API.md have no client yet.
}

}  // namespace pool
