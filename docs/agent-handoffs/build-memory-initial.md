# build-memory — handoff (2026-12-05)

Owner: build-testing. Branch: `feature/build-memory-dec05`.
Goal: lower the peak compiler memory of AIVERSE builds at the source, without throttling parallelism
(owner decision 2026-12-05) and without behaviour changes.

## Measured baseline (owner's Mac, Apple clang 17, run-tests Debug configuration, -j 6, job 50)

1590 units, total CPU 8517 s. Peak RSS per unit: median 0.27 GiB, p90 0.78, p99 2.90, max 4.27.
- Every unit including `apps/client/GameClient.h` (about 24: the client core plus two client frame tests)
  peaked at 2.9-4.0 GiB with 12 MB preprocessed and 45-50 s CPU each. That cluster is the "35 clang at 2-2.8 GB"
  report: they belong to one target, so they compile together.
- Every unit including `engine/view/game/GameView.h` peaked at 1.5-2.2 GiB.
- clang `-ftime-trace` (job 50): the front end dominates (header parsing plus `std::vector` / ECS `Pool`
  template instantiation). Debug info is a minor part (DebugType about 1.4 s of 22 s).
- Flag variants on the 30 heaviest units (job 51): `-gline-tables-only` saves 11% peak RSS and 7% CPU and
  makes objects 5x smaller. `-fno-standalone-debug` saves 7%, `-g0` 12%, Release -O3 11%.
- clang PCH of GameClient.h (job 52): ClientUi 3.02 -> 2.03 GiB, but building the PCH takes 3.47 GiB and a
  527 MB file. The source split below does better.

## Changes

- `tools/buildmem/tu_memory.py`: compiler-launcher logger (peak RSS / CPU per object), `report`, `trace`
  (-ftime-trace summary), `variants`, `sample`. `tools/buildmem/header_cost.py`: cost of every direct
  include of a header, plus a PCH probe.
- `engine/core/Indirect.h`: `aiverse::Indirect<T>`, a heap-owned member that is constructed and destroyed in
  member order and needs only a forward declaration in the header.
- `apps/client/GameClient.h`: 17 heavy members became Indirect (view, renderer, PRISMA, LENS adapter,
  texture graph owner, nature, horizon timing, portrait, FX, scene, minimap, region swipe, entity actions,
  ...), and 15 heavy includes were removed. The class `Minimap` moved to `ClientMinimap.h`. Inline accessors that
  touch those members moved to `GameClient.cpp`. `GameClientMembers.h` bundles the full set for GameClient.cpp.
  Every other unit includes only the headers it uses. ClientUi / Lobby reach `fx_` through 4 private forwarders.
- `engine/view/game/GameView.h`: 13 parts became Indirect (terrain, NEREID legacy water, lights, paint layers,
  ground canvas, ground FX, fog, overlays, field view, planets, planet ground FX, planet flora, geometry
  scene). 12 part headers were removed, and `GameViewParts.h` bundles them. `GameViewTypes.h` holds the API
  value types; `GameView::AssetResidencyStats` / `GraphMaterialTargetInfo` / `GraphImageRootProvider` remain
  aliases of them. `FieldSceneLayer.h` and `TextureGraphResidentOptions.h` were split out of their heavy headers.
  The legacy ImGui editor (`Editor.h`) and `tests/tests.cpp` include `GameViewParts.h`, so their cost is unchanged.
- CMake `AIVERSE_DEBUG_INFO` (empty = unchanged). `./run-tests.sh` defaults to `--debug-info lines`.
- Dropped by owner decision: memory-aware `-j`, the Ninja RAM pool, auto jobs in aiversebuild / studio.

## Result (job 54b: incremental rebuild of the job 50 tree, same flags; affected units only)

72 units: sum of peak RSS 135.0 -> 97.7 GiB (-28%), CPU 2074 -> 1304 s (-37%).
- Client units without `view_`: 2.9 -> 1.0 GiB and 46 -> 13 s each (ClientScript, ScriptUi, ScriptCmd,
  Commerce, City, GameActionsLua, RegionInput, client_controls_frame). ClientBaked 1.26, HostedClient 1.38,
  client_hybrid_ao_frame 1.34.
- Client units that use the view: 2.9 -> 1.6-1.9 GiB (ClientUi 1.90, ClientActions 1.81, Lobby 1.68,
  TopDown 1.61, GamepadHost 1.60, Minimap 1.62, Loading 1.59, Planet 1.88, MinimapPlanet 1.85).
- engine/view/game units: 1.5-1.7 -> 1.1-1.4 GiB (GameOverlays 1.35, GameAnimate 1.30, GameShapes 1.13,
  GameFieldView 1.12, ...); GameFx 1.29, modelview Gallery 1.30, FieldOps 1.10.
- Unchanged or slightly higher because they include the full part set: GameClient.cpp 3.94 -> 4.14,
  tests.cpp 4.27 -> 4.33, GameView.cpp 2.17 -> 2.24, GameTerrain 1.69 -> 1.70.

Checks in the container: clang `-fsyntax-only` of every affected unit, including the ImGui editor, Studio
StudioHost / StudioScene and the Mac-only client frame tests, in Debug, `-DNDEBUG` and `-DAIVERSE_CLIENT_NO_FX`.
`tools/layers/check_layers.py`, `tools/genre/check_registry.py`, `tools/skills/catalog.py check` and
`tools/agents/check_contracts.py` pass.

Tests: see the quick-gate addendum below (job 55: `./run-tests.sh --quick --jobs 12` on the branch).

## Next heaviest (not changed here)
- `tests/tests.cpp` (4.3 GiB, 19.5k lines, includes scattered by section). Splitting it changes registry
  order across units; leave that to the test owners.
- `apps/client/GameClient.cpp` (4.1 GiB): `frame()` needs nearly every member header.
- Studio: `StudioScene.h` costs 2.0 GiB on its own (Linux clang syntax-only) and `StudioHost.cpp` 3.5 GiB;
  only 3 units include it, so the next step there is splitting the 6-7k-line units.
- `Renderer3D.h` (195 units, 0.35-0.45 GiB standalone) has no single dominant include.
