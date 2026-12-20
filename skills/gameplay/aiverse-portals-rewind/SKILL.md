---
name: aiverse-portals-rewind
description: Linked portals with position/velocity/facing transfer and recursive view transforms, plus gameplay time rewind over a bounded snapshot history with an energy budget and PALIMPSEST structural object history.
---

# Portals and time rewind

Header: `<aiverselib/mechanics/PortalsRewind.h>`. Library catalog id `portals-rewind`, CMake target `AIVERSE::lib_portals_rewind`.
Capability area Q4 in `docs/capability-status.json`. Tests: `tests/libraries/policy_mechanics_tests.cpp`.

Deterministic policy: Fixed/integer math, ascending ids, strictly increasing ticks; repeated or invalid input returns nullopt and leaves state untouched. Works in any project: the owner reports facts and applies outputs.

## Use

1. Portals: define pairs (`Portal`: center, normal, up, half size, link). Each tick call `crossPortals(portals, cooldowns, tick, previous, bodies)` after movement and apply the crossings.
2. Rendering recursion: apply `portalTransformPoint/Direction` to the camera once per depth level.
3. Rewind: `recordRewind(config, history, tick, snapshotBytes)` every tick (use mechanics::save output or a world snapshot); `rewindTo(history, tick)` returns the snapshot to restore and spends energy.
4. PALIMPSEST: include <aiverselib/mechanics/portals-rewind/Palimpsest.h>. Attach PalimpsestHistory{owner, pieceId, windowTicks} to one live entity with StructureState. Use stable piece IDs and 1 to 3600 ticks.
5. After damage call history.record(world, owner, tick). The first sample requires a live piece. Query history.at(world, owner, pieceId, tick) for an exact observation. An absent piece differs from an unavailable tick. Neither call changes the structural owner or world clock. Persist with mechanics::save/load (kind 177).
6. This is gameplay rewind; engine/actor rewind history stays lag compensation.
7. Persist PortalCooldowns (kind 203); RewindHistory (kind 204) only for small histories (save limit 1 MB).

## Limits

No portal-in-portal physics for bodies larger than the opening; PALIMPSEST: call `checkPalimpsestRestore(world, owner, tick, original, config, collision, authorize)` with a trusted template and the live collision adapter. The read-only inventory callback checks the current debris ID. Invalid or ambiguous debris, missing support and occupied volume reject the whole proposal. Repeat checks at commit. World mutation remains with the host.
