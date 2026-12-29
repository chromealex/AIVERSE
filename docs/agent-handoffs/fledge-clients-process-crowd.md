# Ordinary CROWD routes and movement

Implementation 5655311263.

Base `a15a4bd609` on `codex/nemi-dec29-port`. The last integration
measurement with `python3 tools/fledge/progress.py` was 31.3% switched
and 55.7% written.

Compared `engine/world/CrowdEcs.h`, `engine/world/fledge/CrowdWays.cpp`,
`engine/world/fledge/Processes.cpp` and the library's `CrowdRoutes.h`,
`WorldProcessesExtendedAuthoring.h`, `WorldProcessesExtendedLinks.h`
and `WorldProcessesSuite.h` with `engine/fledge/game/process_crowd.fdg`.
Call `install(r,items)` when the suite enables CROWD without Surface,
including a map without agents. The returned runtime exposes the live
agent pool to IMPRINT. Links carry full entity generations.

The command owner supplies X,Z pairs to
`assign_route(runtime,agent,points,revision,radius)`. The adapter copies
at most 128 waypoints per route and preserves the navigation revision.
NavMesh remains responsible for finding paths and planning replacements.
`crowd.nav_routes` batches the routes for `crowd_ways.follow`. It commits
the cursor even when reaching the final point leaves no new goal.
`crowd.avoidance` advances the same agents through `crowd.advance`.
The v1 payloads excluding row owner are 61 bytes per agent, 17 per
slot, 41 per preference and 23 plus 16 per waypoint for each route.

Pinned `fledge check` passed. On
`tests/fledge/modules/process_crowd_test.fdg` the interpreter filter
`process crowd` passed 5/5 fixed and 5/5 with `--feature float`
(162 filtered in each). Checked two simultaneous routes, restoration
of their cursors and revisions, replay of the next movement, route
replacement, duplicate tick, stale and invalid targets, damaged route
metadata, reversed agent pool order, fallback to the fourth preferred
slot, collision rejection, and empty installation.

This was a source comparison. No native build or complete match run.
After the build pause run the native route checks in
`tests/fledge/crowd_sites.cpp`, verify the combined CROWD and IMPRINT
save/replay path and check COW rollback. Surface placement and gravity
support require the separate native policy.
