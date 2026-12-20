---
name: aiverse-portals-rewind
description: Linked portals with FOLD surface coordinate mapping, position/velocity/facing transfer and recursive view transforms, plus gameplay time rewind over a bounded snapshot history with an energy budget.
---

# Portals and time rewind

Header: `<aiverselib/mechanics/PortalsRewind.h>`. Library catalog id `portals-rewind`, CMake target `AIVERSE::lib_portals_rewind`.
Capability area Q4 in `docs/capability-status.json`. Tests: `tests/libraries/policy_mechanics_tests.cpp`.

Deterministic policy: Fixed/integer math, ascending ids, strictly increasing ticks; repeated or invalid input returns nullopt and leaves state untouched. Works in any project: the owner reports facts and applies outputs.

## Use

1. Portals: define pairs (`Portal`: center, normal, up, half size, link). Each tick call `crossPortals(portals, cooldowns, tick, previous, bodies)` after movement and apply the crossings.
2. FOLD: include `<aiverselib/mechanics/portals-rewind/Fold.h>`. Call `mapFoldPoint(portals, id, local)` with metre coordinates (right, up, zero). Use the returned surface ID, local and world points. Reject an empty result.
3. Use reciprocal open surfaces with equal apertures, half extents 0.01 to 1000 m, orthonormal frames and speed scale 1. Both directions must match the portal transforms to within 1 mm per axis. For an admitted crossing use `foldRay`, `foldBody` or `foldProjectile`. Resolve the nearest surface before each call and trace the returned remainder. Retain one `FoldBudget` per object or ray for the entire tick. Stop after eight crossings or a refusal. The host owns collisions, region availability and movement authorization.
4. Rendering recursion: apply `portalTransformPoint/Direction` to the camera once per depth level.
5. Rewind: `recordRewind(config, history, tick, snapshotBytes)` every tick (use mechanics::save output or a world snapshot); `rewindTo(history, tick)` returns the snapshot to restore and spends energy.
6. This is gameplay rewind; engine/actor rewind history stays lag compensation.
7. Persist PortalCooldowns (kind 203); RewindHistory (kind 204) only for small histories (save limit 1 MB).

## Limits

No portal-in-portal physics for bodies larger than the opening; rewind of single objects (local time bubbles) is left to the owner.
