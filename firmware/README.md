# Firmware skeleton

**Status: Early stage, not yet functional.**

PlatformIO project for a classic ESP32 module (`board = esp32dev`, Arduino
framework, `platform = espressif32@9.0.0`). GitHub Actions compiles this tree
cleanly for `esp32dev`, both with the default flags and with
`-D POOL_ENABLE_BENCH_GPIO=1`. It has not been flashed to hardware. The
sources are early-stage stubs. A run on a board would print a banner, then:

- `SensorHub::read` returns an invalid sample for every channel
- `Scheduler::tick` forces every load off and refuses to store a schedule
- `Calibration` refuses start, capture, and commit
- `RestApi::begin` prints the draft routes from [../docs/API.md](../docs/API.md)
  and does not open a socket
- `AlertPolicy::consider` does nothing

GPIO in [include/config.h](include/config.h) is documentation. Pins are
configured only if you compile with `-D POOL_ENABLE_BENCH_GPIO=1`. That flag
is off. Turning it on is for an LED on a USB-powered bench, not for a
contactor. Read [../docs/SAFETY.md](../docs/SAFETY.md) before you flash
anything. This tree was not flashed when it was added.

No Wi-Fi credentials exist here. Do not add a secrets header to git. When
networking is eventually designed, keep credentials in a gitignored file.

```text
include/   Public stubs
src/       Implementations that stop short on purpose
platformio.ini
```

CI runs both of these from this directory. The second appends the bench flag
to the flags already in `platformio.ini`. Neither image has been flashed.

```text
pio run -e esp32dev
PLATFORMIO_BUILD_FLAGS="-D POOL_ENABLE_BENCH_GPIO=1" pio run -e esp32dev
```
