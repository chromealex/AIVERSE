# Run shared match and ECS checks with the selected headless simulation
Apps, claude/project-thread-85kgdi.
Implementation 70a828b39d.


The AUTO desktop build now runs the standalone suites alongside native
shared_match and ecs_derived. Compare the native placements, checksums and
save lengths in fledge-sim-shared-triggerlab.md and derived vision checks
in fledge-apps-derived.md. The runner groups the requested cases in one
temporary package to avoid recompiling the simulation for each module.

Reconfigured the root macOS build. CTest parallel_tick, fledge_shared_match
and fledge_ecs_derived passed 3/3 in 90 seconds. Direct float runs passed
42 shared and 6 derived cases. The native shared_match timeout and
ecs_derived scratch assertion remain open. Next add column access checks
before retiring any native coverage.
