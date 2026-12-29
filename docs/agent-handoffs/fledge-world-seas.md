# The seas of planets in a match, in Fledge

Branch `claude/project-thread-1rl4ex`, into `claude/project-thread-85kgdi`. Not connected to C++; what replaces what: "Ready" in
[docs/fledge/world.md](../fledge/world.md).

New in `engine/fledge/game/`: `nereid_water.fdg` (components of water), `nereid_sphere_water.fdg` (what a point of a round sea gets),
`nereid_buoyancy_systems.fdg`, `nereid_interactions.fdg`, `planet_water.fdg` (the systems of a match, their saves, what a unit is given at birth).
`match_setup.fdg` calls `planet_water.setup`; the volume of a sea is made ready again after a save is read.

Compared with the C++ of before the move (Linux container, x64), a checksum every 20th step:

- `planets`: `big_planet` seed 1 for 30 s, `two_worlds` seed 2 for 20 s: the same. This closes the difference named in `fledge-world-leftovers.md`;
- five small maps made for this (hills and flat ground; a still sea, waves, a sea of a kept volume with drifting boats), 20 s each: the same, and all parts
  of the state (112, 112, 113) equal those of an old save. The boats did move.

How to repeat: `tests/fledge/rules/boat_lab.fdg` and `rule_lab.fdg`. Unit tests: `nereid_water` 19, `nereid_interactions` 19.

NOT RUN: float mode, a restore in the middle of a match with a sea of a kept volume, Metal, WebAssembly, MSVC, macOS, iOS, Android, `check_feature.py`.

`engine/fledge/water_world.fdg` of the game clients thread has its own components of bodies, probes and contacts for liquids. When both are on the shared
branch, those of `nereid_water.fdg` go and the match keeps one set of waters.

Next: water of flat maps (the system that samples it, currents, vortices, grades, falls, mouths, obstacles, shores), then the match of characters beside a grid.
