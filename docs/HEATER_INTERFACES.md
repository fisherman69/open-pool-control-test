# Heater enable interfaces

**Status: Research note only. No heater is supported or connected.**

A heater enable request is not the same thing as switching the heater's
power. The interface is model-specific. These manual examples illustrate
three terms a contributor may encounter; they are not a compatibility list.

| Interface | What the manufacturer's documentation shows |
| --- | --- |
| Dry-contact request | The [Pentair MasterTemp guide][pentair], under Remote Control Connections, describes a two-wire Fireman's Switch option. The external control closes a contact in the heater's own control circuit; a dry contact does not supply voltage of its own. The heater still manages heating and its safeties. |
| Millivolt thermostat circuit | [Raypak's millivolt thermostat service document][raypak] covers older models including the 185B and 265B. It describes their dedicated thermostat circuit. “Millivolt” describes the circuit, not approval for an external controller. This service document does not establish a supported remote input. |
| Digital interface | The same [MasterTemp guide][pentair] documents an RS-485 option with Pentair IntelliCenter for control and monitoring. A shared physical bus name does not imply a compatible command protocol or approval for a generic controller. |

For a later design review, record the exact heater model and manual revision,
whether the manufacturer supports external enable, and what the heater does
when the request or controller is lost. Keep “heat requested” separate from
“heater is firing”; a request alone is not feedback. If a supported interface
or its behavior cannot be confirmed, leave the heater unsupported.

The project does not switch heater power, bypass interlocks, or specify
wiring. Follow the [project safety limits](SAFETY.md); any future equipment
work belongs with the manufacturer and a qualified installer.

[pentair]: https://www.pentair.com/content/dam/extranet/nam/pentair-pool/residential/heaters/mastertemp/manual/mastertemp-heater-manual-english.pdf
[raypak]: https://s3.amazonaws.com/AWSProd/sites/raypakcom/documents/instructions/240606.pdf
