// SPDX-License-Identifier: MIT
#pragma once

// The host check only supports logging. GPIO is deliberately not declared:
// an accidental GPIO call in the default build should fail to compile.
struct HostSerial {
  void println(const char*) {}
};

inline HostSerial Serial;
