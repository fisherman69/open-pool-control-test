// Copyright (c) 2026 Paul Thompson
// SPDX-License-Identifier: MIT

#pragma once

namespace pool {

enum class Load {
  Pump = 0,
  Heater,
  Lights,
  Count
};

// Minutes from local midnight. The clock source is not chosen yet.
// An enabled entry must not run until that clock is trusted.
struct ScheduleEntry {
  Load load;
  int start_minute;
  int end_minute;
  bool enabled;
};

const char* load_name(Load load);

class Scheduler {
 public:
  Scheduler() : commanded_on_{}, pins_ready_(false) {}

  void begin();

  // TODO: persist entries and evaluate them. This stub refuses to store.
  // Planned invariants (not separately tested yet):
  //   boot, unknown time, a bad entry, and any fault all force loads off;
  //   a manual "on" does not survive reboot;
  //   losing the network does not turn a load on.
  bool add(const ScheduleEntry& entry);

  void tick(int hour, int minute);
  bool commanded_on(Load load) const;

 private:
  void force_off();
  void write_outputs();

  bool commanded_on_[static_cast<int>(Load::Count)];
  bool pins_ready_;
};

}  // namespace pool
