# Draft bill of materials

**Status: Early stage, not yet functional.**

This is a planning list, not a kit anyone has bought for this project, and not
a wiring diagram. **Every price is an estimate** in US dollars, put here as an
order-of-magnitude reminder. The estimates were not checked against a retailer
while this file was written. They will go stale. Confirm a current price
before you buy. Shipping, tax, and electrician labor are not included.
Electrical labor is often larger than the parts below.

No mains schematic is included on purpose. A licensed electrician designs and
installs mains wiring, bonding, and GFCI or RCD protection. Read
[../docs/SAFETY.md](../docs/SAFETY.md) first.

## Controller, pick a path later

The firmware tree targets the ESP32 path and does not run today. The Raspberry
Pi path has no code.

| Item | Role | Estimated price (USD) | Notes |
| --- | --- | --- | --- |
| ESP32 development board | First firmware target | 8–20 | Logic only. Classic module matching `board = esp32dev`. |
| USB cable and a small breadboard | Bench | 5–15 | Until an enclosure exists. |
| Raspberry Pi class board | Alternate controller | 45–90 | No software in this repo. A Pi 4 or Pi 5 class board. |
| Card and supply for that board | Only if the Pi path is chosen | 15–35 | Estimate, not a specific kit. |

Do not buy both "to be safe" until a path is chosen. The estimates are wide
because board revisions and memory sizes differ.

## Sensing

A pH electrode is not an ESP32-ready part. It needs a high-impedance front end.
ORP can be negative and needs a front end that the ADC can actually read.
Isolation from the water is an open design question. The prices below are for
the class of part, not a recommendation of a brand, and not a claim that the
cheap end of the range is good enough.

| Item | Role | Estimated price (USD) | Notes |
| --- | --- | --- | --- |
| pH electrode | Bench chemistry later | 25–120 | Hobby electrodes drift. Better lab electrodes cost more than this band. |
| pH front end | High-impedance interface | 20–90 | Required. A bare ADC pin is not a front end. |
| ORP electrode | Chlorine proxy later | 25–120 | Proxy only. See the chemistry notes. |
| ORP front end | Level shift into the ADC | 20–90 | Must tolerate a negative probe voltage. |
| Waterproof temperature sensor | Water temperature | 5–20 | One-wire and analog parts both exist. Choice is open. |
| pH buffer kit | Calibration consumable | 15–35 | Typically points near 4, 7, and 10. They expire. |
| ORP check solution | Offset check consumable | 15–40 | Use the solution the electrode maker names. |
| TDS or conductivity probe | Optional | 10–50 | Not a salt test unless the probe says so. |
| Salinity method for a salt cell | Optional | 15–60 | Prefer the method printed on the cell. |
| Flow sensor | Optional, later | 15–80 | A hobby hall-effect sensor is only a bench stand-in. Pool pipe needs a real fitting. |
| Pressure sensor | Optional, later | 15–60 | Pick a range from the filter's gauge, not from this table. |

## Outputs

The controller may someday drive a coil. It does not switch the pool's mains
itself. A relay module in the table is for an LED, or for a low-voltage coil
after a safety review that has not happened.

| Item | Role | Estimated price (USD) | Notes |
| --- | --- | --- | --- |
| Logic-level relay module, a few channels | Bench LED or, much later, a coil driver | 8–20 | **Not rated to run a pool pump.** See safety. |
| Definite-purpose contactor for the pump | Mains load, electrician-installed | 30–100 | Estimate for the part only. The electrician selects it. |
| Heater control path | Whatever the heater manual requires | 0–100 | Often an existing control terminal, not a new power relay. |
| Light switch path | Low voltage or mains, unknown here | 10–60 | Identify the circuit before buying a part. |
| Wet-location enclosure | Keeps the board dry | 20–70 | Installation is part of the electrical work. |
| Low-voltage supply for the logic | Runs the controller | 10–30 | Does not replace code-required protection on the pool circuits. |

## Explicitly not in the first buy

| Item | Why it is listed | Estimated price (USD) |
| --- | --- | --- |
| Peristaltic dosing pump | Later, opt-in, not in the firmware | 40–200 for a hobby pump; chemical-rated gear costs more |
| Chemical tanks, tubing, injectors | Outside this design | Not estimated |
| Cloud subscription | Not part of the plan | None |

## A bench budget, as a guess

If someone later builds only the logic board, one temperature sensor, and an
LED, the parts are on the order of **20–60 USD**, estimate. Adding serious pH
and ORP front ends moves a bench into the **low hundreds of dollars**,
estimate, before any contactor or electrician. These sentences are planning
arithmetic on the ranges above, not quotes.

Related: [../docs/SAFETY.md](../docs/SAFETY.md),
[../docs/ARCHITECTURE.md](../docs/ARCHITECTURE.md),
[../firmware/README.md](../firmware/README.md).
