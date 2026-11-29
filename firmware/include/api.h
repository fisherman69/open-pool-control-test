// Copyright (c) 2026 Paul Thompson
// SPDX-License-Identifier: MIT

#pragma once

namespace pool {

// Draft HTTP surface. begin() does not join Wi-Fi or bind a port.
// Keep the table in src/api.cpp aligned with docs/API.md.
class RestApi {
 public:
  void begin();
};

}  // namespace pool
