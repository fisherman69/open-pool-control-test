# Isolated pH front-end options

**Status: Research note only. No front end has been selected, built, or
reviewed for pool use.**

A glass pH electrode is a high-impedance signal source. Input bias current
and leakage can make the indicated value wrong even if the ADC has ample
resolution. That measurement problem is separate from electrical isolation.
A high-impedance buffer alone does not isolate the probe side from the
controller, host, or other equipment.

| Option | What to review |
| --- | --- |
| Evaluate an isolated instrument or module | Look for manufacturer documentation on the electrode input, the isolation boundary, and its intended environment. Establish whether isolation covers both power and data. An evaluation board's functional isolation is not a rating for use around a pool. |
| Review a separate probe-side digitizer | [Analog Devices CN0326](https://www.analog.com/en/resources/reference-designs/circuits-from-the-lab/cn0326.html) illustrates high-impedance measurement with isolation for both power and data. Use it to understand the design split, not as a board to copy into a controller. A custom implementation would need separate electrical safety and measurement reviews. |
| Study a non-isolated front end as a measurement reference | [TI's LMP91200 documentation](https://www.ti.com/product/LMP91200) explains the low-input-bias problem. It helps compare signal quality, but a buffer or ADC is not an isolation barrier and is not an option for a connected pool. |

Before choosing a path, document the boundary from each probe to the rest
of the system. Include the reference electrode, cable shield, temperature
probe, other probes, USB or service equipment, and any installed equipment
that could create a path around that boundary. Do not assume that an isolated
data link, a battery, or USB power settles the system-level question.

First review the proposed boundary on paper and use synthetic values for
software checks. Any later instrument or assembly review should separate
measurement checks (loading, drift, and temperature) from electrical safety
checks performed by qualified people. Until then, leave the pH channel
invalid. Follow the [project safety limits](SAFETY.md); this note is not a
schematic, wiring procedure, parts recommendation, or pool test plan.
