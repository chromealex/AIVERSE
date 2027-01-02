# Reuse cardinal edges for Skirmish target selection
Apps, claude/project-thread-85kgdi.
Implementation 222a984262.


Compared the flat reachability flood in ComputerPlayerTactics.cpp at
257968fad3 with map_steps._flat_steps and can_step. Use only bits 0–3,
in the original order. Each decision starts with an empty reach array.
Nearest home selection, blocked departures, structure radius, flight and
spherical maps keep their original handling. Never persist the flood.

ground_reach passed both tests in each numeric mode with --interpret.
With imported tests included the counts were 155/155 in each mode.
The old Fledge loop took 117 ms against 101 ms native at 1200 ticks.
tools/fledge/headless_speed.py with the original C++ binary and the new
ARM64 deterministic Release, default Skirmish, seed 1, one worker,
eight alternating pairs after warmup, matched every checkpoint.

| Ticks | C++ loop ms | Fledge loop ms | C++ step us | Fledge step us | C++ p95 us | Fledge p95 us |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| 200 | 14 | 11 | 44.11 | 37.37 | 99 | 56 |
| 1200 | 100.5 | 87.5 | 65.20 | 60.53 | 198 | 204.5 |
| 3600 | 435 | 389.5 | 100.82 | 94.81 | 331 | 262.5 |

Separate 1200-tick recordings matched through byte count 3873,
including 46 commands and final 3903ba358c23ab26. Only the trailing
build string differs (68 and 62 bytes). The 1200-tick p95 remains
higher. Check tail latency across seeds before extrapolating.
Progress 31.3% switched and 57.8% written.
