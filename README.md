# Open Pool Control

An open-source swimming pool control and water-testing project by Paul Thompson.
The aim is a local controller, built around an ESP32 or a Raspberry Pi, that a
person can own outright: schedules for the pump, heater, and lights; water
readings on the bench and later at the pad; and a small API for tools such as
Home Assistant.

> **Status: Early stage, not yet functional.**

This repository is the idea and the early design. It is not a working
controller. There is no prototype, no deployment, and no water-test result
behind these documents. The firmware skeleton is written to print a banner and
leave every output off. It does not read a probe, join a network, or run a
pool. GitHub Actions compiles that skeleton cleanly for the ESP32 target. It
has not been flashed to hardware, and the sources are still early-stage stubs.

## Contents

- [Vision](#vision)
- [Features](#features)
- [Safety](#safety)
- [Repository layout](#repository-layout)
- [Contributing](#contributing)
- [License](#license)

## Vision

Pool equipment is often tied to a vendor app and a cloud account. This project
wants the opposite shape: a controller on the home network, with history kept
locally, and with chemical dosing left out until a later phase that is opt-in
and interlocked.

The first board target in `firmware/` is an ESP32, built with PlatformIO and
the Arduino framework. A Raspberry Pi remains an alternate controller in the
design notes. No Pi program is in the tree.

Nothing here decides whether water is safe to swim in. A test kit and a person
still do that. See [docs/WATER_CHEMISTRY.md](docs/WATER_CHEMISTRY.md).

## Features

These are goals. The "Today" column is the whole of what this repository
actually contains.

| Area | Goal | Today |
| --- | --- | --- |
| Sensing | pH, ORP as a chlorine proxy, temperature, and optional TDS or salinity, flow, and pressure | Stub returns no measurement |
| Calibration | Repeatable probe routines, starting with pH buffers | Stub refuses every call |
| Scheduling | On and off times for pump, heater, and lights | Software state is forced off |
| Outputs | Relay or contactor coils, fail-off when unpowered | GPIO is not configured |
| Alerts | A local signal when a reading leaves a range the operator set | Not implemented |
| History | A local log a person can look back through | Not implemented |
| API | Local REST and MQTT | Draft only, no socket opened |
| Home Assistant | MQTT discovery so entities can show up | Not implemented |
| Dosing | A later, opt-in phase with flow and dose limits | Absent on purpose |

Details and the order of work are in [docs/ROADMAP.md](docs/ROADMAP.md). The
block diagram is in [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md). The draft
HTTP paths and MQTT topics are in [docs/API.md](docs/API.md).

## Safety

Mains voltage at a pool can kill. Pump motors and heaters are not hobby-relay
loads. **Any mains wiring, bonding, or GFCI work needs a licensed electrician.**
This repository is not a wiring diagram and it is not electrical code.

Chemical dosing is not part of the current design. Do not add a dosing pump to
this skeleton. Acids and chlorine products are dangerous when mishandled, and
mixing them can release toxic gas.

The firmware must not be connected to a pump, a heater, a light circuit, a
chlorinator, or pool water. Read [docs/SAFETY.md](docs/SAFETY.md) before any
bench experiment. The only load that document allows for now is an LED on a
low-voltage bench, and even that requires a compile flag that ships off.

This software is not a barrier, a cover, or supervision. It does not prevent
drowning.

## Repository layout

```text
.
├── CHANGELOG.md
├── CODE_OF_CONDUCT.md
├── CONTRIBUTING.md
├── LICENSE
├── README.md
├── SECURITY.md
├── docs
│   ├── API.md              Draft REST and MQTT
│   ├── ARCHITECTURE.md     Block diagram and open questions
│   ├── CALIBRATION.md      Paper pH calibration session, not implemented
│   ├── PH_ISOLATION.md     Isolated pH front-end options, research note only
│   ├── PI.md               Raspberry Pi counterpart, design note only
│   ├── ROADMAP.md          Phases, all of them ahead
│   ├── SAFETY.md           Electrical, chemical, and bench limits
│   ├── WATER_CHEMISTRY.md  Background ranges, not advice
│   └── examples            Downloadable draft API response bodies
│       ├── alerts.json
│       ├── health.json
│       ├── history.json
│       ├── not-implemented.json
│       ├── outputs.json
│       └── sensor.json
├── firmware                PlatformIO ESP32 skeleton, compiles in CI, not flashed
│   ├── include/
│   ├── platformio.ini
│   └── src/
├── hardware
│   └── BOM.md              Draft parts and price estimates
├── tests
│   ├── scheduler           Host check that the scheduler stub stays off
│   └── test_api_routes.py  Draft REST routes stay in sync with firmware
└── .github
    ├── ISSUE_TEMPLATE
    └── workflows
        └── ci.yml          REST sync, host scheduler, and ESP32 builds
```

## Contributing

Design discussion and small, honest patches are welcome. Please read
[CONTRIBUTING.md](CONTRIBUTING.md) and the
[Code of Conduct](CODE_OF_CONDUCT.md). Suggested starter tasks are listed at
the bottom of the roadmap. Say what you did not test.

## License

[MIT](LICENSE). Copyright (c) 2026 Paul Thompson.

The license provides the software as-is and disclaims warranty. On top of
that, this tree is not fit to control pool equipment. Safety limits are in
[docs/SAFETY.md](docs/SAFETY.md).
