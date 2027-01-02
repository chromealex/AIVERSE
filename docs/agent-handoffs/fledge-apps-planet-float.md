# Default float planet demo to standalone Fledge
Apps, claude/project-thread-85kgdi.
Implementation 179415ed76.


The exact planet demo without optional physics now selects standalone
nemi_headless in either mode. Keep foreign native directories and the forest
physics host on compatibility builds. Pass the configured mode to the planet test.

tests/tools/fledge_headless_auto.cmake passed including explicit and inferred
float installer and cycling physics. Real Release AUTO selected program.c.
First generation failed during temporary directory cleanup due to .DS_Store.
Normal rebuild passed. fledge_headless_planet.py --numeric-mode float passed
at tick 120 (a9657310208d75d1). fledge_headless_processes.py passed all four
float cases against pre-switch C++ 257968fad3 including byte parity and
cross-loading both directions.

tools/fledge/headless_speed.py, six alternating pairs after warmup, one worker,
seed 1, 2400 ticks, matching checksums. Median loop milliseconds, native to
Fledge, demo 31.5 to 23, banks 176.5 to 137, forest 99.5 to 30.5, grass 96
to 27. Mean step and p95 also improved for each case.

Progress 31.3% switched, 58.1% written. Next compare the physics-enabled
installer once the pinned compiler includes Box3D. No C++ removed.
