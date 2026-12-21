# Contributing

Open Pool Control is an early design by Paul Thompson. The firmware does not
run a pool. Contributions should keep that honesty intact.

Please read [docs/SAFETY.md](docs/SAFETY.md) and the
[Code of Conduct](CODE_OF_CONDUCT.md) before you start.

## What is useful right now

- Corrections to the docs, especially safety wording that could be read as a
  wiring guide
- Design notes that mark open questions as open
- Small firmware changes that keep outputs off and networking off
- Tests or examples that lock in the draft API without pretending a server is
  running
- Sourcing notes for the bill of materials, with the date and the fact that a
  price is an estimate

## What to avoid

- Descriptions of lab results, deployments, or water tests. There are none in
  this repository. Do not add claims that hardware was built or that a reading
  was verified unless the change includes evidence a reviewer can check.
- Default Wi-Fi passwords, tokens, or any other secret.
- A path that turns a relay on, opens a network listener, or drives a dosing
  pump. Those need a written safety story in the same change, and dosing is
  out of scope until the later phase in [docs/ROADMAP.md](docs/ROADMAP.md).
- Mains wiring instructions. Point readers to a licensed electrician instead.
- Presenting [docs/WATER_CHEMISTRY.md](docs/WATER_CHEMISTRY.md) as advice for a
  specific pool.

## How to propose a change

1. Open an issue using a template, or start from the suggested starter tasks
   in the roadmap. Labels already available on the repository include
   `good first issue` and `help wanted`.
2. Keep the pull request focused. Say what is still unfinished.
3. If you change a draft REST path or MQTT topic, update
   [docs/API.md](docs/API.md) and the route table in
   `firmware/src/api.cpp` together.
4. If you change behavior that could affect electrical or chemical safety,
   update [docs/SAFETY.md](docs/SAFETY.md) in the same pull request.

The firmware tree has not been built or flashed as part of the work that added
it. Please do not report a green hardware run unless you actually performed
one and you describe the bench setup. A bench setup means a low-voltage board
and an LED at most. It does not mean a pump.

## Check draft REST routes

From the repository root, run `python3 -m unittest discover -s tests -v`.
The test compares the method and path declarations in [docs/API.md](docs/API.md)
with the firmware's draft route table. It reads source files only and does not
start a server or require a board. Use a standalone inline-code line for each
route in the API draft, with example query parameters on that line if needed.

## Commit messages

Use a short sentence that says what changed. The MIT license in
[LICENSE](LICENSE) covers contributions to this repository.

## Conduct

Be respectful. Report conduct problems privately, as described in the
[Code of Conduct](CODE_OF_CONDUCT.md). Do not file public issues for incidents.

## Maintainer

Paul Thompson. A separate private email for security or conduct reports is not
published yet.
