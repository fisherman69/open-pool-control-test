# Raspberry Pi counterpart

**Status: Design note only. No Raspberry Pi process exists.**

A future local process could mirror the [ESP32 skeleton](../firmware/README.md)
without adding a second API. The first milestone would be an offline stub
that logs its status and leaves hardware alone.

| ESP32 piece | Future Pi stub |
| --- | --- |
| Startup | Log the early-stage status, then initialize the in-memory stubs. Do not configure GPIO or open a listener. |
| Sensor hub | Return an invalid sample for every channel. In the draft API, use `valid: false`, `value: null`, and no observed timestamp. |
| Calibration | Refuse start, capture, and commit. Keep no session or stored coefficients. |
| Scheduler and outputs | Reject schedule entries and keep every commanded state off, even if the host clock looks valid. Do not touch output pins. |
| History and alerts | Store no samples and send no alerts. |
| REST and MQTT | Log the draft REST route list. Do not bind a socket, connect to a broker, or publish discovery messages. |

The [API draft](API.md) defines the method/path pairs and payload shapes
for a future implementation. Until the server exists, this note does not
imply any HTTP status or response is actually served.

A later host-only test could exercise these stubs with fake inputs: check
that readings stay invalid, calibration and schedules are refused, and
no GPIO or networking calls are made. Such a test would check software
behavior only. It would say nothing about physical outputs or water safety.

Hardware and network work remain separate [roadmap](ROADMAP.md) phases.
The [safety limits](SAFETY.md) apply to either platform. There is no dosing
function or hardware hookup in this proposal.
