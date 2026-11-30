# Roadmap

**Status: Early stage, not yet functional.**

Every phase below is a plan. Phase 0 is the only one this commit touches, and
all it adds is documents plus a firmware skeleton that does not measure or
switch anything. No phase has a prototype result behind it.

Dosing stays last, opt-in, and off by default. It does not start until the
interlock rules exist on paper and a person has chosen to enable them. They
do not exist yet.

## Phase 0 — Publish the design

**Goal.** A public tree that states the idea, the safety limits, the draft
API, and a non-functional ESP32 project.

**Exit, when this is true.** A new reader can tell what is planned and what is
not implemented, without reading the commit history.

This commit is that publication. It is not a working device.

## Phase 1 — Bench temperature, LED only

**Goal.** On a bench, an ESP32 reads one waterproof temperature sensor and
lights an LED when a placeholder schedule says the "pump" would be on. The LED
is the only load. Readings are printed on a serial console and labeled as
bench data.

**Not in this phase.** Pool water, probes in a body of water, mains, contactors,
a heater, or any claim that the temperature is accurate enough for chemistry.

**Exit, when this is true.** Someone other than the author can rebuild the
firmware from the repo, see the LED follow a schedule, and see the documented
failure: if the clock is unset, the LED stays off. That demonstration has not
happened.

## Phase 2 — pH and ORP on the bench

**Goal.** Read a pH probe and an ORP probe through a real high-impedance front
end, with the isolation question in
[ARCHITECTURE.md](ARCHITECTURE.md) answered by a design a reviewer can inspect.
Calibrate pH against at least two buffers. Show the slope and the temperature
next to the result. Compare the bench reading to a DPD free-chlorine test and
a pH test kit, and record both numbers. ORP stays a proxy, not a chlorine
concentration.

**Exit, when this is true.** A written bench note in the repo shows the
buffers used, the computed slope, the meter it was checked against, and the
cases where the reading was discarded. No such note exists.

## Phase 3 — Scheduler that fails off

**Goal.** Daily on and off times for three named loads (pump, heater, lights),
still driving LEDs. Unknown time, a bad entry, a crash, and a reboot all leave
every load off. A manual "on" does not come back after a reboot.

**Exit, when this is true.** Host-side tests cover those cases, and a bench
note shows the LEDs. Tests of that kind are not in the tree.

## Phase 4 — Local REST

**Goal.** Bind a listener only on the local network and serve the paths in
[API.md](API.md), including honest `valid: false` samples until a channel
works. No cloud account. Authentication is an open design item and has to be
settled in this phase before the listener is reachable from more than the
bench host.

**Exit, when this is true.** The documented requests match the running server
on a single machine. That server does not exist.

## Phase 5 — MQTT and Home Assistant

**Goal.** Publish the same readings to a broker the operator runs on their own
network. Add Home Assistant MQTT discovery for sensors and for output state.
Do not add a switch that can turn a load on until Phase 3's fail-off behavior
is real and the safety note says command topics are allowed.

**Exit, when this is true.** A home lab shows entities appearing from discovery
messages this repo documents. That lab does not exist.

## Phase 6 — History and alerts

**Goal.** Store samples locally. Raise an alert when a channel the operator
has configured leaves a range. Deliver the alert on the local network first
(MQTT or the REST list). Losing the network must not turn equipment on.

**Exit, when this is true.** A test injects an out-of-range sample and the
alert is recorded, and a test injects a missing clock and shows no equipment
command. Those tests do not exist.

## Phase 7 — Flow and pressure

**Goal.** Optional sensors. Flow is a yes or no the software can explain
(pulses seen, or a switch), checked by the builder against the plumbing, not
assumed. Pressure is stored so a person can compare it with the filter's own
gauge. Neither sensor doses chemicals. A later dosing phase may refuse to run
without flow; this phase only records the signals.

**Exit, when this is true.** Bench or pad notes show the sensor reading beside
a mechanical gauge or a bucket test, with the error written down. No such note
exists.

## Phase 8 — Dosing, opt-in, later

**Goal.** Only after the phases above, and only behind a flag that defaults to
off. A peristaltic pump would be allowed to run only when all of the following
are true: a person has enabled dosing, flow is confirmed, the calculated dose
is under a per-event cap and a per-day cap, the relevant probe is inside its
calibration age, and any fault, stalled flow, or reboot stops the pump in the
off state. The chemical, the tube material, and the installation are outside
this software and need a qualified person.

**This phase has no design document yet beyond the rules in the previous
paragraph and in [SAFETY.md](SAFETY.md).** Do not start it early.

## Explicitly out of scope

- A phone app store listing or a required cloud account
- Declaring water safe, or replacing a DPD test kit
- Public-pool code compliance or health-department reporting
- Hot-tub control. Hot-tub chemistry and temperature targets differ; see the
  chemistry notes
- Certification, insurance, or a claim of fitness for unattended operation

## Suggested starter issues

These are not filed automatically. They are scoped so a first contribution can
land without touching mains or chemicals. Use `good first issue` for the
smaller ones and `help wanted` where judgment or research matters.

| Suggested title | Label | Why it is small enough |
| --- | --- | --- |
| Host-side test that the scheduler stays off | good first issue | Locks the stub behavior. Needs a seam that does not require the ESP32 toolchain. |
| Check the REST route table against `docs/API.md` | good first issue | The draft and `firmware/src/api.cpp` can drift. A test or a single shared list would catch that. |
| Add JSON examples for the draft responses | good first issue | Files under a `docs/examples/` folder, copied from the API doc, with `valid` left false. |
| [Document the calibration session on paper](CALIBRATION.md) | good first issue | Buffers, temperature, slope check, and a commit that stays refused. No hardware. |
| Correct the Home Assistant discovery examples | help wanted | Check them against the current MQTT discovery schema. The examples are untested. |
| Research note on an isolated pH front end | help wanted | Citations and options only. Not a circuit to build onto a powered panel. |
| Note how heaters expect to be enabled | help wanted | Dry contact, millivolt, or something else, from manuals, summarized. No wiring steps. |
| One-page Raspberry Pi counterpart | good first issue | Map the same stubs to a future process in `docs/PI.md`. No new runtime. |

Related: [ARCHITECTURE.md](ARCHITECTURE.md), [SAFETY.md](SAFETY.md),
[../CONTRIBUTING.md](../CONTRIBUTING.md).
