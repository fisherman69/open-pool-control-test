# Security policy

## Current status

Open Pool Control is an early-stage design repository. The firmware is a
non-functional skeleton of stubs. It does not measure water, open a network
listener, or switch pool equipment. It has not been flashed as part of the
work that added it.

This tree is **not intended for live pool control or mains electrical
control**. Do not connect it to a pump, heater, light circuit, chlorinator,
dosing pump, or pool water. Read [docs/SAFETY.md](docs/SAFETY.md) before any
bench experiment.

## Supported versions

There is no tagged release. Only the current `main` branch is maintained, and
only as design notes plus stubs.

## Reporting a vulnerability

Please report security issues privately. Do not open a public GitHub issue
for a vulnerability.

Use GitHub private vulnerability reporting:

1. Open the repository on GitHub.
2. Go to the **Security** tab.
3. Choose **Report a vulnerability**.

If that form is unavailable, contact the maintainer, Paul Thompson, through a
private channel. A public security email is not published yet.

Include a short description, the affected files or commit, and steps to
reproduce if you have them. Do not include secrets, live credentials, or
instructions for attacking a third-party system.

## What to expect

Reports will be reviewed as time allows. Because the project is not a working
controller, many findings will be design or documentation issues rather than
exploits against a running device. Safety limits for electrical and chemical
work remain in [docs/SAFETY.md](docs/SAFETY.md).
