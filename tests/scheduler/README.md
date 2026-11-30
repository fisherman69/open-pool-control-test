# Host check for the scheduler stub

Run from the repository root with a C++17 compiler:

```sh
work=$(mktemp -d)
c++ -std=c++17 -Wall -Wextra -Werror \
  -Itests/scheduler -Ifirmware/include \
  firmware/src/scheduler.cpp tests/scheduler/test_scheduler.cpp \
  -o "$work/test_scheduler" &&
  "$work/test_scheduler"
```

A passing check exits silently. It compiles the existing scheduler with the
default GPIO-off setting and a logging-only Arduino header. It checks that
all loads stay commanded off during startup, after refused schedule entries,
across the proposed schedule window, and after reinitialization. It does not
exercise electrical outputs or implement the planned scheduler.
