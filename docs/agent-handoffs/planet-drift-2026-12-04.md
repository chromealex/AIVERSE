## 2026-12-04 Planetary current transport

codex/planet-drift-dec03 at 85a0410663f59c7770c89eedef6aaff4b622bc32 on e9002c89780adf1fb8d0b2629b4a9d819b56132c.
NEREID advectSphereCurrent uses the existing fixed flow. The GameCore adapter selects pure mobile naval units and non-unit WaterDrifterComponent debris only on opt-in seas. The marker is persisted only when drift is installed. Maps without drift keep their old pipeline. No new shader or fluid solver. Kinematic only, one adjacent cell per tick, no independent rigid-body integration or wave matching.

Initial 100-step test failed radial precision. Corrected truncation on the dominant axis and reran with the original threshold. Both sphere and GameCore CTests passed. Tested six faces, reversed speed, pause, barriers, a face crossing, a second body, rollback and disk replay. Release tests/checksums/check.sh matched 96 fixtures. Studio --planet-current passed map_set, metadata lookup, map JSON and undo. MCP audit passed 495 registrations, 18 families. Skill catalog and strict audit passed. Site validation failed for missing completion date. See docs/evidence/planet-drift-20261204.json and its log. Next correct the date, repeat verification and run the Mac quick suite. Other platforms and visual waves untested.

Paths
- apps/studio-native/tests/StudioSessionTests.cpp
- docs/agent-handoffs/planet-drift-initial-2026-12-03.md
- docs/agents/feature-policy.json
- docs/devlog/systems.json
- docs/features/planet-current-drift.json
- docs/planets.md
- engine/game/Planets.cpp
- engine/world/nereid/NereidSphereDrift.h
- skills/world/aiverse-planets/SKILL.md
- tests/ecs_nereid_sphere_water_test.cpp
- tests/world_processes_gamecore_native_test.cpp
