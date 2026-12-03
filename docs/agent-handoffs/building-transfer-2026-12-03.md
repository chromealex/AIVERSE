# Building transfers, 2026-12-03

Building circulation owner, codex/building-route-dec03 at 33f208dd9caef478be5d3c1799b081b411cb5ec0. Paths

- docs/agent-handoffs/building-room-route-initial.md
- docs/agents/feature-policy.json
- docs/devlog/systems.json
- docs/building-runtime-circulation.md
- engine/systems/BuildingRouteExecutor.h
- engine/systems/BuildingCirculationRuntime.h
- tests/libraries/building_structure_graph_tests.cpp
- skills/world/aiverse-building-gen/SKILL.md
- docs/agent-handoffs/building-transfer-2026-12-03.md

The original executor accepted the first real connection with a substituted non-adjacent destination. An isolated reproduction failed before the change. The executor now checks the pair in either order, rejects unsupported actions and keeps the onboard reservation on rejected replans. Exterior ladders cannot become a normal walk in room planning. No data layout or API migration.

The real generated three-storey graph has a closed upper stair and closed lower lift link for this test. Both directions required stair, passage, pickup, boarding, ride and exit. The controller advances in 100 ms ticks. The movement owner is simulated by explicit arrival acknowledgements. Incorrect acknowledgements, missing controller, closed connections, unsupported actions and replans while aboard were tested. Native C++20 and optimized builds passed, optimized graph suite wall time 0.23 s. 309 skills validated, strict audit and site check passed. Reports in docs/evidence/building-route-20261203.json and .log.txt.

Next run integrated CTest including native building lockstep and replica, then Mac quick before squash. Actual continuous actor collision traversal and cabin rendering are separate open roadmap rows. Windows, Android and those physical and visual checks were not run here.
