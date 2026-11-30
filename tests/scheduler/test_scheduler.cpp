// SPDX-License-Identifier: MIT
#include <cassert>

#include "config.h"
#include "scheduler.h"

static_assert(POOL_ENABLE_BENCH_GPIO == 0, "check the default GPIO-off build");

namespace {

constexpr pool::Load kLoads[] = {
    pool::Load::Pump, pool::Load::Heater, pool::Load::Lights
};

void expect_all_off(const pool::Scheduler& scheduler) {
  for (const pool::Load load : kLoads) {
    assert(!scheduler.commanded_on(load));
  }
}

}  // namespace

int main() {
  pool::Scheduler scheduler;
  expect_all_off(scheduler);
  scheduler.begin();
  expect_all_off(scheduler);

  for (const pool::Load load : kLoads) {
    assert(!scheduler.add({load, 480, 540, true}));
    assert(!scheduler.add({load, 480, 540, false}));
    assert(!scheduler.add({load, 540, 480, true}));
    expect_all_off(scheduler);
  }

  scheduler.tick(7, 59);
  expect_all_off(scheduler);
  scheduler.tick(8, 0);
  expect_all_off(scheduler);
  scheduler.tick(8, 30);
  expect_all_off(scheduler);
  scheduler.tick(9, 0);
  expect_all_off(scheduler);
  scheduler.tick(-1, -1);
  expect_all_off(scheduler);

  scheduler.begin();
  expect_all_off(scheduler);
}
