# API draft

**Status: Early stage, not yet functional.**

This is a contract sketch. No process listens for it. The ESP32 sketch prints
the same paths on the serial port and does not open a socket, start Wi-Fi, or
connect to an MQTT broker. If this document and `firmware/src/api.cpp` ever
disagree, fix them in the same change. Neither has been exercised against a
running server.

The shape we want, once a server exists:

- Base path `/api/v1` on the controller, reachable only on the local network.
- JSON bodies, UTF-8.
- Times as ISO-8601 UTC strings, or `null` when the clock is not trusted.
- Numbers only when `valid` is true. Otherwise `value` is `null`. Do not send
  `0` to mean "no sample."
- Authentication is **not designed**. Do not expose a future listener beyond
  the bench host until that design is written down. A LAN is not a trust
  boundary by itself.
- There is no dosing route. Do not add one under `/api/v1` until the opt-in
  phase in [ROADMAP.md](ROADMAP.md) has a real interlock design.
- There is no route that forces a pump, heater, or light on. Output state is
  read-only in this draft so a client cannot energize equipment through HTTP.

## Errors

Planned error body:

```json
{
  "error": "not_implemented",
  "functional": false,
  "detail": "Early stage, not yet functional."
}
```

| Situation | Planned status |
| --- | --- |
| `GET /api/v1/health` | 200, with `functional` set false |
| Any other route in this draft, until it is built | 501 and the body above |
| Unknown path | 404 |
| A command that would turn a load on | Not a route. Do not return 200 for a made-up path that does this |

`functional: false` means the device should not be trusted to measure or to
switch. It is not a degraded-but-ok mode.

## Health

`GET /api/v1/health`

```json
{
  "name": "Open Pool Control",
  "api": "v1-draft",
  "status": "Early stage, not yet functional.",
  "functional": false,
  "network": "down"
}
```

## Sensors

`GET /api/v1/sensors`

`GET /api/v1/sensors/{channel}`

`channel` is one of: `ph`, `orp`, `temperature`, `tds`, `salinity`, `flow`,
`pressure`.

Planned list item, and the only honest payload today if a server existed:

```json
{
  "channel": "ph",
  "value": null,
  "unit": "pH",
  "valid": false,
  "observed_at": null,
  "quality": "not_implemented"
}
```

| Channel | Unit in the API | Notes |
| --- | --- | --- |
| `ph` | `pH` | Dimensionless. Needs a high-impedance front end and a two-buffer calibration. |
| `orp` | `mV` | Proxy only. Not free chlorine in ppm. May be negative once a front end exists. |
| `temperature` | `C` | Celsius on the wire. A display may convert. |
| `tds` | `ppm` | Optional. Often a NaCl-referenced estimate, not a lab TDS. |
| `salinity` | `ppm` | Optional. Follow the salt cell's own meaning of the unit. |
| `flow` | `L/min` | Optional. `valid` stays false until the meter is checked against a known volume. |
| `pressure` | `kPa` | Optional. Gauges are often marked in psi. Convert at the edge, store kPa. |

`quality` is a short token such as `not_implemented`, `uncalibrated`,
`stale`, or `ok`. Only `ok` may accompany `valid: true`. The token list is
not closed; unknown tokens must be treated as not valid.

## Calibration

`GET /api/v1/calibration`

`POST /api/v1/calibration/{channel}/start`

`POST /api/v1/calibration/{channel}/points`

`POST /api/v1/calibration/{channel}/commit`

Planned point body:

```json
{ "known": 7.0, "unit": "pH" }
```

A start call would eventually open a session and record the buffer
temperature. A commit call would eventually store a slope and an offset and
would refuse a slope that is physically implausible. **All three POSTs are
unimplemented and must fail.** The skeleton's C++ functions return false and
store nothing. No nominal pH is written back as if it had been measured.

## Schedules and outputs

`GET /api/v1/schedules`

`PUT /api/v1/schedules/{load}`

`load` is one of: `pump`, `heater`, `lights`.

Planned schedule body:

```json
{
  "load": "pump",
  "enabled": false,
  "start_minute": 480,
  "end_minute": 720
}
```

`start_minute` and `end_minute` are minutes from local midnight. The time zone
source is undecided. If the clock is not trusted, a future implementation
stores the entry only when `enabled` is false, or it rejects the PUT. It does
not apply an enabled schedule without a clock. That logic is not written.

`GET /api/v1/outputs`

```json
{
  "outputs": [
    { "load": "pump", "commanded_on": false, "feedback": "none" },
    { "load": "heater", "commanded_on": false, "feedback": "none" },
    { "load": "lights", "commanded_on": false, "feedback": "none" }
  ]
}
```

`feedback` is `none` until a current sensor or an auxiliary contact exists.
`commanded_on: false` does not prove a contactor is open. It only describes
software state. In this skeleton that state is always false.

No `POST /api/v1/outputs/{load}` route is part of the draft.

## History and alerts

`GET /api/v1/history?channel=ph&from=&to=`

Planned response shape:

```json
{
  "channel": "ph",
  "samples": []
}
```

Paging, when it exists, can be a `cursor` query parameter. No store exists
today, so the only honest list is empty, and the route should still be 501
until the store exists. An empty 200 would look like a working logger.

`GET /api/v1/alerts`

```json
{ "alerts": [] }
```

Same rule: 501 until an alert policy exists. Limits are operator-set. There is
no factory limit that means "safe."

## Downloadable draft responses

These JSON files mirror the examples above. They are fixtures for docs and
client tests. They are not responses captured from a running controller.
The sensor fixture has `valid: false` and `value: null`. The empty history
and alerts fixtures show planned body shapes, not successful responses
from implemented endpoints.

- [Not implemented](examples/not-implemented.json)
- [Health](examples/health.json)
- [Sensor](examples/sensor.json)
- [Outputs](examples/outputs.json)
- [History](examples/history.json)
- [Alerts](examples/alerts.json)

## MQTT topics

Prefix: `openpool/`. Nothing publishes to it. QoS and retained flags are
undecided; do not assume QoS 1 or a retained birth message until a broker is
actually in use.

Planned publish topics:

| Topic | Payload |
| --- | --- |
| `openpool/health` | Same fields as `GET /api/v1/health` |
| `openpool/sensor/ph` | One sensor object, as in the REST list |
| `openpool/sensor/orp` | Sensor object, unit `mV` |
| `openpool/sensor/temperature` | Sensor object, unit `C` |
| `openpool/sensor/tds` | Sensor object |
| `openpool/sensor/salinity` | Sensor object |
| `openpool/sensor/flow` | Sensor object |
| `openpool/sensor/pressure` | Sensor object |
| `openpool/output/pump` | `on` or `off`, matching commanded state only |
| `openpool/output/heater` | `on` or `off` |
| `openpool/output/lights` | `on` or `off` |
| `openpool/alert` | A single alert object, later |

The output topics use the words `on` and `off` so a person reading a log is not
decoding `1` and `0`. They report the command the firmware last wanted. They
are not proof the contactor moved.

Planned subscribe topics: **none.** A `set` topic that turns a load on is
intentionally missing. Add one only after the fail-off rules in
[ARCHITECTURE.md](ARCHITECTURE.md) are implemented and covered by tests, and
only with the safety note updated in the same change.

## Home Assistant

Discovery would use Home Assistant's MQTT discovery prefix. These payloads are
illustrations for a later firmware. They have not been imported into Home
Assistant. Check the current discovery schema before anyone publishes them.
The placeholder `unique_id` values must not be copied onto two devices.

Sensor, `homeassistant/sensor/openpool/ph/config`:

```json
{
  "name": "Pool pH",
  "state_topic": "openpool/sensor/ph",
  "value_template": "{{ value_json.value }}",
  "unit_of_measurement": "pH",
  "unique_id": "openpool-placeholder-ph",
  "availability_topic": "openpool/health",
  "availability_template": "{{ 'online' if value_json is mapping and value_json.get('functional') is sameas true else 'offline' }}",
  "payload_available": "online",
  "payload_not_available": "offline",
  "device": {
    "identifiers": ["openpool-placeholder"],
    "name": "Open Pool Control"
  }
}
```

Only a health payload containing the JSON boolean `"functional": true`
marks the pH entity available. False, missing, or unexpected values mark it
unavailable. Availability is separate from the reading: if the entity is
available but a sample has `"value": null`, the numeric sensor state is
unknown.

See Home Assistant's [MQTT discovery](https://www.home-assistant.io/integrations/mqtt/#mqtt-discovery)
and [MQTT sensor](https://www.home-assistant.io/integrations/sensor.mqtt/#state_topic)
documentation for the topic format and numeric state handling.

Pump state as a binary sensor with **no** `command_topic`,
`homeassistant/binary_sensor/openpool/pump/config`:

```json
{
  "name": "Pool pump commanded",
  "state_topic": "openpool/output/pump",
  "payload_on": "on",
  "payload_off": "off",
  "unique_id": "openpool-placeholder-pump",
  "device": {
    "identifiers": ["openpool-placeholder"],
    "name": "Open Pool Control"
  }
}
```

Do not add a Home Assistant switch, light, or climate entity that publishes a
command until command topics exist in this document.

Related: [ARCHITECTURE.md](ARCHITECTURE.md), [SAFETY.md](SAFETY.md),
[WATER_CHEMISTRY.md](WATER_CHEMISTRY.md).
