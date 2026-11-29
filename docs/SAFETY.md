# Safety

**Status: Early stage, not yet functional.**

Do not use this repository to run a pool. The firmware has not been built,
flashed, or tried on hardware as part of the work that added it. It is a
skeleton. Connecting it to pool equipment would be an experiment with live
water, live mains, and unfinished software. Do not do that.

This file is a warning and a boundary. It is not electrical code, not a wiring
diagram, not a chemical procedure, and not professional engineering advice.

## The short version

- Do not connect this firmware to mains, a pump, a heater, a light circuit, a
  chlorinator, or a dosing pump.
- Hire a licensed electrician for mains wiring, for bonding and grounding, and
  for GFCI or RCD protection. Pool areas are wet locations. Local rules apply.
  This project does not restate those rules and cannot waive them.
- Hobby relay boards are not pool-pump controllers.
- Do not mix pool chemicals. Chlorine products and acid can release toxic gas
  if they are combined.
- Dosing is a later phase and it is not in the firmware. Do not improvise one.
- A controller is not a substitute for a barrier, a cover, or supervision, and
  it does not decide whether water is safe to enter.

## Electrical

Mains voltage can kill. A pool pump is an inductive motor load. A small relay
module sold for lamp demos can weld its contacts, overheat, or start a fire on
that load, and a stuck contact can leave a pump running. The design this
project hopes to reach, and has not reached, is narrower than "a relay on the
pump":

- The controller board switches a low-voltage coil, or a dry contact the
  equipment manual already provides.
- The device that switches mains is a contactor rated for the motor or the
  heater, chosen by a licensed electrician.
- That contactor opens when its coil is unpowered.
- The branch circuit is protected the way the applicable code requires,
  including the ground-fault protection that applies to the pool equipment.
- Line wiring, bonding of the pool structure, and grounding stay with that
  electrician. Do not invent a bonding jumper because a sensor was added.

Heaters differ. Some use a dry contact or a millivolt circuit on a control
terminal. Cutting the heater's supply with a hobby relay is not a default this
project will ever document. Read the heater manual and have a qualified person
do the work.

Lights may be low voltage or mains. If you cannot tell which, stop and ask an
electrician before choosing a switch.

The GPIO numbers in `firmware/include/config.h` are placeholders for a future
bench board. They are not a pinout to wire. The skeleton does not configure
those pins unless a compile flag, `POOL_ENABLE_BENCH_GPIO`, is set to `1`.
The flag ships as `0`. Turning it on is still only permission to drive an LED
from a USB-powered board on a bench. It is not permission to attach a
contactor.

Keep mains terminals out of the same ad-hoc box as probe wiring. Use an
enclosure that is appropriate for the location. The bill of materials does not
specify that enclosure's installation.

A USB port is not magic isolation. Probe grounds, pool water, and other
equipment can form conductive paths. Electrical isolation between each water
probe and the controller is an open design question written down in
[ARCHITECTURE.md](ARCHITECTURE.md). Until that design exists and has been
reviewed, do not put a probe from this project into a pool, and do not assume
a bench supply makes the water side safe.

## Chemical

Follow the label on the product you actually have. Do not mix chemicals
together. Do not "see what happens" with acid and a chlorine product in one
bucket. Store incompatible products apart from each other, and store them so
fumes are not eating a circuit board in a shed.

Adding chemicals to a pool is outside the current software. The planned
controller does not calculate a dose. [WATER_CHEMISTRY.md](WATER_CHEMISTRY.md)
is background reading, not a dosing chart.

A future dosing phase, if it is ever built, has to be opt-in and has to fail
off. The minimum bar, none of which is implemented:

- A person turns dosing on. The default is off, including after reboot.
- A flow signal must show that water is circulating. No flow, no dose.
- A single dose and a daily total are capped in software, and the cap is
  checked before the pump runs.
- A stale calibration or a missing reading stops dosing.
- The dosing pump's unpowered state is off, and a fault or a reboot returns it
  there.
- Tube material, check valves, and chemical compatibility come from the pump
  and chemical makers, not from this README.

Do not bolt a peristaltic pump onto the skeleton because the roadmap mentions
one.

Sensors do not retire a test kit. Confirm sanitizer and pH with a DPD kit on a
schedule you would keep even if this project someday works. Public-health
pages cited in the chemistry notes say to test at least twice a day when a
pool is in use.

## People and water

Software that turns a pump on does not watch swimmers. Barriers, covers,
alarms where they are required, and supervision are separate from this
project. Do not describe Open Pool Control as a safety system for swimmers.

The firmware must not be the thing that says the water is safe. ORP is only a
proxy. A reading can be wrong because of a dirty probe, a bad calibration, a
missing isolation stage, or a bug. Treat every number this project might
someday show as unverified until a person checks it.

## Bench experiments, when any exist

None have been done in this repository. If you later try the skeleton on a
desk:

- Power the board from USB or another low-voltage source.
- The only load is an LED or something equally small.
- Do not add water, chlorine, or acid to the experiment. The skeleton does not
  read probes, so there is nothing chemical to learn from it.
- Unplug the board before you move a wire.
- If a pin gets hot, unplug the board. Do not "see if it settles."

## Reporting a hazard in the docs

If a sentence in this repository reads like permission to wire mains, to mix
chemicals, or to trust a reading, open an issue and quote the sentence. That
is a documentation bug, and it matters more than a style nit.

Related: [ARCHITECTURE.md](ARCHITECTURE.md),
[WATER_CHEMISTRY.md](WATER_CHEMISTRY.md),
[../hardware/BOM.md](../hardware/BOM.md),
[../firmware/README.md](../firmware/README.md).
