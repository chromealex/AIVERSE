# Headless map analysis, 2026-12-29

Port `494620130e` with the pinned compiler `daf7494932`. The branch measurement
from `python3 tools/fledge/progress.py` was 31.3% moved and 55.4% written.

The headless check uses a fresh, unstepped simulation. Opening potential
gates mutates only that private grid. `game/headless_softlock.fdg` maps the
ECS owners, transforms, units, buildings and trigger state into a typed
scene. Both the native packet reader and this new caller share
`softlock_map.prepare`. The existing grid, puzzle solver, reachability search,
report and PNG formatter supply the rest.

Ran the five vault cases from `tests/softlock_mcp.py` with the native macOS
runner. Removed the path added by the file writer before taking FNV-1a of
compact JSON. The new module test matches all four full report hashes and
the unknown goal error in fixed and float modes. A first compiler check
caught invalid u8 casts. Typed byte arrays fixed them.

| Case | Native exit | Report | Hash |
| --- | ---: | --- | ---: |
| Falling grille | 1 | stuck | 17615678191379826297 |
| Key moved | 0 | safe | 6639609353023680504 |
| Sokoban | 0 | safe | 4521296782808559464 |
| Cornered box | 1 | no-goal | 2570761396054113901 |
| Unknown area | 2 | softlock.goals[0] | |

The new test also checks the PNG signature. It does not compare the image
pixels. Next verify the file writer through the standalone CLI on the same
cases. The editor still needs its native SoftlockMap.cpp entry point.
