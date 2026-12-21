# Architecture

**Status: Early stage, not yet functional.**

This is a sketch of a controller that does not exist yet. Boxes in the diagram
are goals. The firmware files that share their names are stubs. Where a choice
is still open, it is listed under [Open questions](#open-questions) instead of
being drawn as a settled part.

## Context

The controller would sit on the home side of the network. It would read
sensors, keep a short history, publish that history locally, and switch
low-voltage coils for a pump, a heater, and lights. Mains wiring stays outside
the board, in contactors a licensed electrician installs. See
[SAFETY.md](SAFETY.md).

```mermaid
flowchart TB
  subgraph sensing [Sensing]
    ph[pH probe]
    orp[ORP probe]
    temp[Temperature sensor]
    tds[TDS or salinity optional]
    flow[Flow sensor]
    pressure[Pressure sensor]
  end

  subgraph control [Controller firmware]
    hub[Sensor hub]
    cal[Calibration]
    sched[Relay scheduler]
    hist[History log]
    policy[Alert rules]
  end

  subgraph field [Field outputs]
    pump[Pump contactor coil]
    heater[Heater control]
    lights[Lights]
  end

  subgraph access [Local access]
    rest[REST API]
    mqtt[MQTT]
    ha[Home Assistant]
  end

  ph --> hub
  orp --> hub
  temp --> hub
  tds --> hub
  flow --> hub
  pressure --> hub
  hub --> cal
  hub --> hist
  hub --> policy
  sched --> pump
  sched --> heater
  sched --> lights
  hub --> rest
  hub --> mqtt
  policy --> mqtt
  mqtt --> ha
```

Today the sensor hub returns an invalid sample, calibration refuses to start,
the scheduler forces every load off, history and alerts do not run, and the
REST code prints its route list on the serial port without opening a socket.
MQTT and Home Assistant are documents only.

## What a reading is supposed to become

This sequence is the intended path. The replies in the middle are what the
skeleton does now.

```mermaid
sequenceDiagram
  participant Probe
  participant Hub as SensorHub
  participant Cal as Calibration
  participant Api as RestApi
  Probe->>Hub: raw signal someday
  Hub->>Cal: request adjustment
  Cal-->>Hub: not implemented
  Hub-->>Api: sample marked invalid
  Note over Api: No socket is opened
```

A sample the API eventually returns should carry the channel, a number or
null, a unit, a `valid` flag, a timestamp, and a short quality string. Until
a driver and a clock exist, `valid` is false and the timestamp is null. A
zero must not be read as a real pH or a real pressure. The C++ struct uses a
non-finite value together with `valid == false` for that reason.

Commanded output is a different fact from flow. A future status payload should
be able to say "pump command off" and "flow unknown" at the same time. The
draft API keeps those on separate fields.

## Firmware map

The ESP32 tree is the only code. It targets a classic ESP32 module via
PlatformIO (`board = esp32dev`, `platform = espressif32@9.0.0`) and the
Arduino framework. CI compiles it. It has not been flashed in this repository.

| Piece | File | Behavior in this tree |
| --- | --- | --- |
| Startup | `firmware/src/main.cpp` | Prints the early-stage banner and calls each stub |
| Pins and name | `firmware/include/config.h` | Placeholder GPIO numbers. Bench GPIO flag defaults off |
| Sensors | `firmware/src/sensors.cpp` | Every channel is invalid |
| Scheduler | `firmware/src/scheduler.cpp` | `tick` clears every load. `add` refuses to store |
| Calibration | `firmware/src/calibration.cpp` | Start, capture, and commit return false |
| REST | `firmware/src/api.cpp` | Prints the draft routes. Binds nothing |
| Alerts | `firmware/src/alerts.cpp` | `consider` returns without sending |

A Raspberry Pi port would use the same block names and the same draft API so a
client would not care which board it talks to. That port has not been started.
See the [Raspberry Pi counterpart](PI.md) for the proposed stub mapping.

## Planned fail-off rules

These are invariants for a later scheduler. They are not enforced by tests yet.
The stub matches them only in the weakest way: it never turns anything on, and
it does not configure pins unless `POOL_ENABLE_BENCH_GPIO` is set to `1` at
compile time. That flag ships as `0`. Even with the flag on, the allowed load
is an LED on a bench, not a contactor.

- Boot leaves every load off.
- If the clock is not trusted, every load stays off.
- A schedule entry that is incomplete or inverted does not turn a load on.
- A manual on-request does not persist across reboot.
- Any fault the firmware can detect forces the outputs off.
- Losing Wi-Fi or the MQTT broker does not turn a load on.
- The GPIO line drives a coil or an LED. The contactor, if one is ever
  installed, must open when the coil is unpowered. An electrician chooses and
  installs that contactor. This software is not that installation.

There is no dosing block in the firmware. The later phase, if it is ever
built, would sit behind a flow check and a default-off flag:

```mermaid
flowchart LR
  enable[Person enables dosing]
  flow[Flow confirmed]
  caps[Under dose caps]
  calok[Calibration still in date]
  pump[Dosing pump]
  enable --> gate[Interlock]
  flow --> gate
  caps --> gate
  calok --> gate
  gate --> pump
```

All five of those boxes are undeveloped. The arrow is a requirement list, not
a component that exists. See phase 8 in [ROADMAP.md](ROADMAP.md).

## Sensing notes that affect the hardware

A glass pH electrode has a very high source impedance. It needs a
high-impedance front end. Wiring the electrode straight to an ESP32 ADC will
not produce a meaningful pH. ORP can swing negative, and the ESP32 ADC only
measures a positive range, so a future front end has to shift or scale that
signal on purpose. Temperature belongs in the pH calculation because the
electrode slope changes with temperature. None of that analog design is in
this repository, and this file is not a schematic. See the
[isolated pH front-end options](PH_ISOLATION.md) for design trade-offs and
what would need review.

TDS and salinity are separate channels in the draft API because a salt
chlorine generator's label speaks in salinity, while a cheap conductivity pen
is often scaled as TDS against a reference salt. They may share one probe
later. The split is there so the software does not pretend one number is both.

Flow and pressure are optional. They are useful as records, and flow is a
likely input to a future dosing interlock. They are not optional safety
devices in the current tree, because the tree does not act on them.

## Local interfaces

REST and MQTT are specified as a draft in [API.md](API.md). The broker, if one
is added, would be one the operator runs. There is no cloud broker in the
plan. Home Assistant would learn entities from MQTT discovery messages. The
first discovery examples are sensors and a state-only binary sensor. They
omit a command topic so a copied example cannot turn a pump on.

No authentication scheme is chosen. A listener that is open on a LAN is not a
finished design. Phase 4 in the roadmap blocks "reachable from more than the
bench host" on that decision.

## Open questions

- Which isolated pH and ORP front end to use, and how each probe's reference
  ties to the rest of the plumbing.
- Whether the first real clock is NTP, a battery-backed RTC, or both. Until
  one is trusted, schedules stay off.
- Where history lives: on-chip flash, a microSD card, or the MQTT broker's
  store. Flash wear is part of that choice.
- How alerts leave the board after the local log exists.
- How a particular heater expects to be enabled. Many want a dry contact on a
  control circuit rather than a relay in the power feed. The manual and an
  electrician decide. This repo will not publish a one-size wiring diagram.
- Whether pump scheduling should refuse to start when a flow or pressure
  signal is missing, or should only record the mismatch. Recording is the
  earlier step.
- Token, password, or network isolation for the local API.
- How close the Raspberry Pi path needs to stay to the ESP32 stubs before any
  second implementation starts.

Related: [API.md](API.md), [SAFETY.md](SAFETY.md),
[../firmware/README.md](../firmware/README.md),
[../hardware/BOM.md](../hardware/BOM.md).
