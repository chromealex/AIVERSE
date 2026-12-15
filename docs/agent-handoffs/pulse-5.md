# PULSE 5.0.0 investigations

The four 4.2.0 features remain delivered. The five 5.0.0 items in 4b74a8b015
are development work on a separate branch. No merge into the 4.2 release line.

Delivery scope
- Host and source attribution for ECS, Lua, assets, platform waits and shared GPU timing.
- Per-frame regression checks, repeated local scenarios and before/after verification.
- Identity-bound Studio heat map and investigation of individual frame scopes.
- Bounded recovery of recent observations after an abnormal exit.
- Device evidence, repeatable overhead checks and explicit local CI reference management.

Owners: client for source measurement, analysis for repeatability, Studio for the map,
integration for recording, platforms, reports and documentation. No game state changes.
Plan only, tests not run for these additions. See docs/features/pulse.json.

Plan commit 14694ffaa951c0cfa716850d966d3267b3953172 updates this handoff and
docs/features/pulse.json. No runtime tests for this planning change. Next implement
the bounded recorder, source probes, replay and map overlay on separate branches.
