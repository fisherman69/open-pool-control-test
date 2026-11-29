# Water chemistry notes

**Not professional advice.** These are general notes for people designing the
controller. They are not a prescription for your pool, not a medical opinion,
and not a setpoint file for the firmware. Health rules, surface warranties,
and product labels all outrank this page. When they disagree with a number
below, follow them and ignore this page.

**Status: Early stage, not yet functional.** Nothing in the firmware compares a
reading to these figures. No water has been tested with this project.

A future screen should still tell the operator to confirm pH and free chlorine
with a test kit. Public guidance from the U.S. Centers for Disease Control and
Prevention (CDC) Healthy Swimming program says residential pool owners should
test free chlorine and pH at least twice a day, and more often when many
people are swimming, and that a DPD kit is more accurate than strips. Those
pages are the background for the chlorine and pH rows below. They can change.
Read the current page before you use a number:

- [Home Pool and Hot Tub Water Treatment and Testing](https://www.cdc.gov/healthy-swimming/about/home-pool-and-hot-tub-water-treatment-and-testing.html)
- [Guidelines for Keeping Your Pool Safe and Healthy](https://www.cdc.gov/healthy-swimming/safety/what-you-can-do-to-stay-healthy-in-swimming-pools.html)

Figures below were taken from those pages while this file was drafted
(November 2026). This project does not turn them into control targets.

## What this controller is not for

- It is not a hot-tub controller. CDC's notes for hot tubs differ, including a
  higher chlorine floor and advice not to use cyanuric acid there.
- It is not a bromine-pool controller. One CDC page describes a typical bromine
  range of about 3–8 ppm. That is out of scope here.
- It does not measure free chlorine directly. ORP is only a proxy.
- It does not decide that anyone may swim.

## Figures people commonly look up

| Quantity | What shows up in public guidance | How this repo treats it |
| --- | --- | --- |
| pH | CDC Healthy Swimming: 7.0–7.8 for pools. Those pages also say chlorine kills germs less well as pH rises, especially above 8, and that a low pH is harder on equipment. | Background only. Not loaded as a firmware setpoint. |
| Free chlorine | CDC: at least 1 ppm in pools, and at least 2 ppm when cyanuric acid or stabilized chlorine is used. A companion CDC page calls about 1–4 ppm a typical chlorine range. | Not a direct sensor in the plan. Confirm with a DPD kit. |
| ORP | No single target is adopted here. Operator sheets in different places cite different millivolt floors, and they are not the same thing as a free-chlorine test. | Display as a proxy someday, beside a reminder to use a test kit. Never as a swim / don't-swim output. |
| Temperature | A comfort choice for a swimming pool. This file does not recommend one. Spas run hotter and are outside this design. | A planned sensor. Not evidence of control. |
| Total alkalinity | Operator guides often repeat roughly 80–120 ppm as a band that makes pH easier to hold. That figure is not taken from the CDC pages above. | Not sensed in the current plan. Not a setpoint. |
| Calcium hardness | Depends on the surface. Plaster, vinyl, and fiberglass are not the same. | No number is set here. Follow the surface maker. |
| Cyanuric acid | When it is present, CDC wants the higher free-chlorine minimum above. How many ppm of cyanuric acid to hold is a label and local-rule question. Too much of it is one reason a chlorine test can look fine while ORP falls. | Not sensed. Not a setpoint. |
| Salinity | Salt chlorine generators publish a range on the cell's own label. Those ranges are often a few thousand ppm and they are not interchangeable. | Optional later. Use the cell's test method, not a guess. |
| TDS | A conductivity reading scaled to some reference. It is not the same number as salinity, and it is not "water quality" by itself. | Optional later. Do not treat a TDS pen as a salt test unless its documentation says so. |
| Flow | The pump and filter labels state a design flow. A useful software signal at first is flow or no flow, checked by the builder. | Optional sensor. Not an interlock until a later phase says so. |
| Pressure | Meaningful only next to that plumbing's clean baseline and the filter's gauge. | Optional sensor. No universal psi figure. |

## ORP, a bit more carefully

ORP is a voltage. It responds to the sanitizer, and also to pH, cyanuric acid,
temperature, and whatever organic material is in the water. Two pools can show
similar free-chlorine tests and different ORP readings. A high chlorine test
does not prove a high ORP, and a high ORP does not report a chlorine
concentration in ppm.

Some public operator checklists mention a floor around 650 mV, and some notes
aimed at commercial pools use higher bands. Those sources do not agree. They
are not a law for every backyard, and this repository does not pick a winner.
The firmware will not ship with an ORP number that forces equipment or dosing
to move.

If ORP is shown in a later version, the screen should name the unit
(millivolts), show whether the probe's calibration or offset check is stale,
and point back to a DPD test.

## How a future controller should behave around these numbers

This is a product goal, not behavior of the current code.

- Store the operator's chosen alert limits as their configuration, with no
  factory limit that claims to be "safe."
- Default alerts to off until a person sets them.
- Show `valid: false` whenever the probe, the front end, or the calibration is
  missing. Do not substitute a typical pH such as 7.4.
- Record the time and the calibration identity next to a sample once a clock
  exists. There is no clock in the skeleton.
- Keep dosing out of the alert path. An out-of-range pH is a message to a
  person, not a command to a pump, until the later opt-in phase exists and the
  person has enabled it.

## Calibration, in principle

pH electrodes are usually checked with at least two buffers (often near 7 and
near 4 or 10, depending on the water). The slope depends on temperature, so a
careful routine records the temperature of the buffer, not only the buffer's
nominal pH. ORP checks are a different procedure and use a reference solution
the probe maker names. Temperature sensors need an ice or ambient comparison
before anyone trusts a tenth of a degree.

None of those routines are implemented. `firmware/src/calibration.cpp` returns
failure for start, capture, and commit. Writing the routine down in more
detail is one of the suggested starter tasks in [ROADMAP.md](ROADMAP.md).

Related: [SAFETY.md](SAFETY.md), [API.md](API.md),
[ARCHITECTURE.md](ARCHITECTURE.md).
