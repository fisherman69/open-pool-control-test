# Changelog

All notable changes to this project are documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/).
This repository has no tagged release yet.

## [Unreleased]

### Added

- Early-stage ESP32 PlatformIO skeleton under `firmware/` (`esp32dev`, Arduino
  framework, `espressif32@9.0.0`). The sketch prints a banner, leaves outputs
  off, and does not read a probe, join a network, or run a pool. It has not
  been flashed to hardware.
- Draft REST, MQTT, and Home Assistant API spec in `docs/API.md`, with JSON
  fixtures in `docs/examples/` (`alerts.json`, `health.json`, `history.json`,
  `not-implemented.json`, `outputs.json`, `sensor.json`). No process listens
  for the draft API.
- Design notes: `docs/ARCHITECTURE.md`, `docs/SAFETY.md`,
  `docs/WATER_CHEMISTRY.md`, `docs/PI.md` (Raspberry Pi counterpart),
  `docs/PH_ISOLATION.md` (isolated pH front-end options), and
  `docs/CALIBRATION.md` (paper pH calibration session; calibration is not
  implemented). Also present: `docs/ROADMAP.md` and `hardware/BOM.md`.
- REST route sync test (`tests/test_api_routes.py`) that compares draft REST
  paths in `docs/API.md` with the firmware route table. It reads source files
  only and does not start a server.
- Host C++ scheduler test (`tests/scheduler/`) that checks the scheduler stub
  stays commanded off. It does not exercise electrical outputs.
- GitHub Actions CI (`.github/workflows/ci.yml`) for the REST route sync, the
  host scheduler check, and ESP32 builds with default flags and with
  `-D POOL_ENABLE_BENCH_GPIO=1`.
- Project files: `README.md`, `CONTRIBUTING.md`, `CODE_OF_CONDUCT.md`,
  `LICENSE` (MIT), issue templates, `CHANGELOG.md`, and `SECURITY.md`.

### Notes

- Status remains early stage and not yet functional. The tree is not intended
  for live pool control or mains electrical control.
