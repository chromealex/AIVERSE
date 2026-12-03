---
name: aiverse-imprint
description: Use AIVERSE IMPRINT for Persistent footsteps, scent, trace deposits, decay and diffusion sourced from real actor movement.
---
# IMPRINT — AIVERSE skill

## When to activate
Persistent footsteps, scent, trace deposits, decay and diffusion sourced from real actor movement.

Typical requests: footprints, vehicle trails, scent tracking, residue, trace AI. Use this skill only for this mechanic; for multi-system orchestration see `skills/world/aiverse-world-processes/SKILL.md`.

## Canonical code and API
- **Gameplay headers:** `libraries/include/aiverselib/world/ImprintEcs.h`, `libraries/include/aiverselib/world/ImprintTrails.h`.
- **Authoritative ECS:** `imprint::Cell, Link, Deposit, Tracker`.
- **Lifecycle:** `aiverse::lib::worldprocess::installSuite(sim,flags) with flags.imprint=true`; per-tick behavior: `imprint::sampleMotion(world,tracker,tick,xCm,zCm) then stampMotion then advance`. Install once in the authoritative `Simulation::setup` phase, before the persistence registry seals; don't install the same system twice via suite and direct calls.
- **CMake target:** no dedicated `AIVERSE::lib_*` target for this skill. This is an opt-in existing-native-module gameplay recipe (`runtime: none` in `skills/catalog.json`). The actual project links its established `AIVERSE::libraries` and any optional host owners (Box3D, Renderer3D, PHYSIS, TerraWeave) only when needed.
- **Studio-authored components:** `ImprintCell, ImprintLink, ImprintDeposit, ImprintTracker`. These are map authoring fields, not a writable duplicate of live ECS output.
- **Adjacent adapters:** `ImprintCrowdBridge.h`, `examples/world/world_processes_native/README.md`, `WorldProcessesQueries.h`. Native project integrations are optional; include only in the target that already owns those subsystems.

## Minimal C++20 usage pattern
```cpp
#include "aiverselib/world/ImprintEcs.h"
aiverse::lib::worldprocess::SuiteFlags flags;
flags.imprint=true;
aiverse::lib::worldprocess::installSuite(sim,flags);
// Sample real movement at the authoritative barrier:
imprint::sampleMotion(world,trackerEntity,tick,xCentimetres,zCentimetres);
// Installed systems stamp before diffusion.
```

If using normal GameCore map projects instead of a custom module, prefer the compiled opt-in `world_processes` native module and Studio. Example fragments: `examples/native/world_processes/authoring-examples.json`; native setup/lifecycle: `examples/native/world_processes/README.md`.

## Do not cross these ownership boundaries
No replacement for VFX decals, PHYSIS weather, movement/ActorMotor or 3D ground surface. Tracker needs explicit Cell target; automatic world-position to cell query is not yet complete.

## Acceptance checklist (execute when user lifts test deferral)
- Threshold spacing, multiple actors same Cell, no duplicated samples per tick, predictable fade, stale refs, rollback and presentation read-only.
- Verify C++ compilation, CTest source and actual run outcome; include GCC/Clang, ASan/UBSan where supported.
- Check authoritative tick order, World snapshot/COW, persistent schema IDs, clean reload, rollback/replay checksums, malformed input rejection, and expired Entity generation references.
- If the feature is visually observable, capture **real** native Studio/game screenshots with source SHA and platform/backend provenance; do not use fabricated renders as QA proof.
- Stage12/20/21 current tracer/Studio tests deferred.

## Handoffs and current verification
- Read matching `docs/handoffs/world-processes-stage12-imprint-circuit-2026-11-23.md`, `docs/handoffs/world-processes-stage20-crowd-navmesh-imprint-movement-2026-11-23.md`, `docs/handoffs/world-processes-stage21-imprint-tracker-studio-2026-11-23.md` (some stage handoff names contain extra suffixes; search `docs/handoffs/world-processes-stage*` when needed).
- The PR is **DRAFT**; latest source changes have **not** been verified by a completed full native build or end-to-end scene test. Do not infer production readiness from the presence of API/docs.

## Cross-cutting contract
- Read `AGENTS.md`, `docs/agents/ecs.md`, `docs/ecs-mechanic-composition.md`, and `skills/world/aiverse-world-processes/SKILL.md` only as necessary for system boundaries.
- All live game state must be ECS-owned: `World` + `Simulation`. C++20, stable packed-generation `Entity` links in memory; map authoring stores only stable document ID strings. Never serialize ephemeral ECS slot numbers.
- Integration is opt-in. For regular GameCore maps, compile `examples/native/world_processes/WorldProcessesModule.cpp`, enable `{"id":"world_processes"}` in the project's `rules.json` `nativeModules`, and use the existing `StudioSession` map component authoring. Actual adapter: `aiverselib/world/WorldProcessesNativeModule.h` consumes `GameCore::matchMap()` + `mapPlaced()`.
- Shared standalone/linked map schemas: `aiverselib/world/WorldProcessesAuthoring.h`, `WorldProcessesLinkedAuthoring.h`, `WorldProcessesExtendedAuthoring.h`, `WorldProcessesExtendedLinks.h`. `WorldProcessesMapHydration.h` resolves live ECS owners with strict validation before installing/creating components.
- In Studio use existing Add Component, reference picker, Scene gizmos and native `MapDoc` Undo/Redo. For live observation use `WorldProcessesInspector.h`/`WorldProcessesExtendedInspector.h`, never writable runtime clones.
- After each implementation step add a new `docs/handoffs/world-processes-stage*.md` describing code paths, API, ownership, branch/commit, actual tests/results, missing features and exact next action. Update agent guidance; do not merge unverified code into main.
- Current source is in draft PR #112 on `feature/world-processes-experimental`. New Stage11+ features are **source-only, not confirmed compiling or passing runtime tests**. The user deferred testing; do not describe old Stage05 successful tests as proof of these newer files.

## Stage 89: planetary IMPRINT
`ImprintSurfaceTrails.h` indexes existing active IMPRINT Cells by canonical Surface cell IDs from their Transform. Duplicate cells resolve to smallest packed Entity, except the tracker's authored cell is preferred when colocated. `stampSurfaceMotion` uses authoritative source Transform and same-body chord ground distance (minimumDistance in cm with existing world-unit conversion); stamps only current represented destination, not interpolated paths. Transit/off-map, missing target/position, disabled tracker, or changed body/source resets history; no phantom deposits. Planet GameCore installs this instead of legacy XZ/CROWD producer before diffusion, with opt-in persistent `imprint.surface_history`; planes keep original manifest. Custom native hosts must install one producer only, register history, and schedule after their movement. PHYSIS environmental erosion remains a future explicit adapter. Tests authored, not run; see stage89 handoff.

### Stage 20I4 — pressure contacts and sparse fine snow imprints

PHYSIS still owns the water-equivalent mass; snow contact changes geometric bulk/depth only. Opt-in native host calls `installPlanarSnowContacts` or `installPlanetSnowContacts` after existing snow/climate and actual contact producers, before persistence seals; explicit standalone initialize/advance APIs are also available. One shared `SnowLoadContact` ECS input per preallocated sample entity, with canonical snow-column Entity generation, local sub-bin u/v, completed tick, actual normal load in mN, covered area in cm² and active flag. No automatic contacts from actor Transform, camera, wheel visuals or particles. The producer owns real support/contact geometry, distributes load among feet/wheels/pads and splits footprints at coarse-cell/planet chart boundaries. `locatePlanarSnowContact` and `locatePlanetSnowContact` map actual supplied positions, the planet path also requires expected stable body ID. `rasterizeSnowContactRectangle` resolves a bounded half-open Q16 local rectangle to <=256 occupied bins, quantizes covered area to cm² and preserves its integer normal load exactly via prefix differences. `publishSnowContactSamples` writes existing sample slots and disables unused ones. Repeated real contacts form tracks; no guessed path across an airborne gap. Arbitrary rotated/mesh contact rasterization and automatic physics producers are not included.

`SnowContactConfig`: default 64 subdivisions per side (2..1024, sparse), yield 5 kPa, full response 120 kPa, indentation rate 150 mm/s, cap 250 mm, fillPermille 1000; native fixed tick rate bound to snow owner. These are authored response coefficients, not a measured constitutive snow model. Pressure = normalLoadMilliN * 10 / coveredAreaCm2 in Pa, scaled by fraction of bin covered. Multiple same-bin samples combine loads once per tick with capped covered area (approximate union for overlap). Sub-bin integer areas partition each parent area exactly; planet uses uniform parametric subareas of the existing approximate reference footprint. Limits: 4096 sample entities, 32768 sparse track records, 4096 touched parent columns, parent area <=1e11 cm² with >=1 cm² per bin. No dense per-cell fine allocation. The fixed-point indentation kernel retains fractional rate carries and caps bulk loss by existing packed-density floor; actual SWE/water volume is unchanged. Planet writes exact existing AreaSnowColumn.bulk only; plane writes ceil Q16 SnowpackLayer.depth and persists a bounded fractional geometric-loss remainder (not a second water ledger). Climate still operates on rounded planar depth; exact conservation is water mass, not a full physical fine-volume reconstruction. Local shape recovery uses actual accepted fresh snowfall, clamps on shrinking/fully melted snow and does not restore physical bulk. Inactive planar chunks retain their traces without new contact compaction. Stale input ignored; future/bad current samples reject the batch; stable sorted planning and staged World publication. No automatic eviction at caps.

Separate opt-in schemas `physis.snow_load_contact` / `physis.snow_contact_state` v1 serialize bounded track/remainder state, configuration and tick; staged load validates owner identity, sites and area bounds. Existing PHYSIS climate/plane/planet snow schemas are unchanged when disabled. Planar immutable `SnowHeightField` now captures same-tick sparse fine residual. Global cell-centre bilinear interpolation across negative coordinates, climate and tile boundaries, approximate area-weighted mean correction (coarse depth already includes compaction) and nonnegative clamp. Fine and mean changes/removals enter existing dirty halos even when coarse centimetre samples are unchanged. Existing mesh/SpatialWorld collision publication consumes identical offset samples; actual track visibility/contact resolution depends on terrain tessellation (not automatic adaptive subdivision). Planet exact bulk compaction reaches existing coarse snow-top geometry; `samplePlanetSnowTrackRelief` exposes fine residual inside canonical cell with a zero-at-edge taper. Fine planetary mesh/collision and continuous across-face footprint reconstruction are still pending. IMPRINT gameplay traces remain a separate mechanic, no duplicate snow authority.

Verification: exact standalone pressure kernel, sparse track lattice and retained oracle compiled on Linux Clang C++20 with UBSan and GCC C++20/portable Fixed multiply with UBSan, warnings-as-errors. Both PASS with identical output: 20/60 Hz indentation=9830 Q16 raw, 100000 randomized bounded bulk updates (94497 compacted), unchanged SWE, 400000 relief samples (201115 changed covered by dirty halo) per variant. 19 source/identity checks PASS; canonical snow/Surface files unchanged. Native `physis_snow_contacts` and extended `terraweave_review_fixes` fixtures authored for ECS sample/rectangle, replay/save, stale/future guard, fill/melt, same-body planet compaction and actual mock-RHI/SpatialWorld fine-only invalidation. Full engine/CMake CTest, real native contacts/Box3D, GPU, Studio, catalog, visual/performance acceptance NOT RUN. See `docs/agent-handoffs/physis-snowpack-stage20i4-2026-12-01.md` / `docs/handoffs/macro-stage20i4-snow-contacts-2026-12-01.md`.
