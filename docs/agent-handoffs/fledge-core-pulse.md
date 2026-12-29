# PULSE in Fledge

Branch `claude/project-thread-mg3t7w`, lands in `claude/project-thread-85kgdi`.

- `engine/fledge/flight.fdg`: a frame (`Frame`), the recorder (`Flight`), work by its owners (`Owners`), steps of the platform, lines of JSON.
- No side in C++ on purpose (user, 2026-12-29: no time for bridges that will not stay). `engine/pulse/*.h` stays until its callers are Fledge:
  `apps/client/ClientPulse*.h`, the Lua hosts, `Simulation.cpp`, the windows and devices.
- Checked, old headers beside the module in one program: 600 random captures, 9,695,536 steps, 22 MB of JSON lines, 0 differ. Numbers are compared by
  value: the old code writes 17 digits, Fledge the shortest text that reads back the same.
- Not run: speed; `pulse_*` tests of the tree run the old headers.
- Next: `engine/livepatch` without the files that hold the C++ `Simulation`.
