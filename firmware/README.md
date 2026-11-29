# Firmware skeleton

**Status: Early stage, not yet functional.**

PlatformIO project for a classic ESP32 module (`board = esp32dev`, Arduino
framework). It has not been built or flashed in this repository. The sources
are written so that a future run would print a banner, then:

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

The draft build command, unverified:

```text
pio run -e esp32dev
```
