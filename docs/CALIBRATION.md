# pH calibration session on paper

**Status: Design sketch only. Calibration is not implemented.**

The [API draft](API.md#calibration) names start, points, and commit. Today all
three operations refuse, and nothing is stored. This note describes a
future pH session with invented data only. It is not a probe procedure,
pool-water guidance, or an ORP calibration design.

| Step | Proposed session behavior |
| --- | --- |
| Start | Open one temporary session for the pH channel. Retain the previously accepted calibration, if one exists. |
| Record reference points | Use two distinct reference buffers bracketing the intended measurement range. For each, keep the buffer value at its recorded temperature, the temperature, and the signed probe response in millivolts. A supplied buffer value is a reference, not a water measurement. |
| Check and preview | Refuse missing, repeated, unstable, or non-finite points. Do not assume a default temperature if it is missing. Estimate the slope in mV/pH and check its sign and magnitude against limits for the chosen probe, front end, and temperature. Keep those limits open until the hardware design and a bench check exist. |
| Commit | A future implementation would require a valid preview before saving coefficients as one update. Refusal leaves previous coefficients unchanged and never turns a reference value into a valid sensor sample. In today's stub, commit always refuses. |

The buffer value can differ from its label value when the temperature changes.
The future session should use the buffer maker's value for the recorded
temperature rather than treating a label or a generic slope as a pass rule.
See the [USGS pH measurement chapter](https://www.usgs.gov/publications/chapter-a64-measurement-ph)
for background on recording buffer temperature and checking electrode response.

## Invented example

| Reference pH at recorded temperature | Temperature (°C) | Synthetic response (mV) |
| ---: | ---: | ---: |
| 7.00 | 25 | 0 |
| 4.00 | 25 | 177 |

The sample arithmetic is `(177 - 0) / (4.00 - 7.00) = -59 mV/pH`.
It illustrates the units and sign, not an acceptance threshold. A repeated
reference pH makes that division undefined; a missing temperature prevents
the check. All three examples still leave commit refused in the current
stub. They are not readings and do not change the API draft.
