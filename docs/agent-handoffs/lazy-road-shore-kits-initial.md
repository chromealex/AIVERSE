# Road and shore kit textures are made only when a map needs them

## Problem

`RoadView::init` generated every road kit texture on the CPU (`roadkit::texture` for all materials) plus the marking atlas and the verge atlas (`roadkit::vergeAtlas`), and uploaded them. `GameShoreView::init` generated the road kit textures again plus the shore stone, rock, sand and foam textures. GameView initialises both views on every map load. Only a map with a `roadNetwork` draws roads and only a map with a `waterNetwork` draws shores, but every map paid for the generation.

An experiment build that skipped the kit textures measured on web: Galaxy S7 Chrome first map frame 11.8 s to 8.7 s, Galaxy J5 about 4 s earlier at the same point, desktop about 0.8 s of 2.4 s. These numbers come from that experiment build, not from this branch.

## Change

Code commit: fa6e11a3b0 (base: main 139da2913d).

- `engine/roads/RoadView.cpp`, `engine/roads/RoadView.h`: new private `RoadView::ensureKit(dev)`. It holds the former kit code of `init` (kit textures, materials, the paint atlas from `roads/markings.png` or generated, the verge atlas) and runs once. `prepareRebuild` calls it on the published owner when the network is not empty or a road-tool ghost is on, before the candidate copies `images_`/`materials_`. The legacy `draw` path calls it before a direct `buildGhost`. `init` keeps the decal pipeline and the paint texture cache set-up and clears `materials_`.
- `engine/view/game/GameShoreView.cpp`, `engine/view/game/GameShoreView.h`: new private `GameShoreView::ensureKit(dev)` with the former kit code of `init` (road kit textures, shore textures, custom `shoreTypes` textures through the reader). `prepareRebuild` calls it when the water network is not empty. `init` clears `materials_`.

Kept as before:
- The kit belongs to the published view. Candidates borrow it; `shutdown` destroys it after the idle proof.
- A GPU allocation failure throws. A partial kit stays in `buildingKit_` until the idle-gated `shutdown`; a later retry retires the leftover through the GPU retirement queue before it builds a new kit.
- `ensureKit` does not change `stateRevision`: nothing published draws the new handles, and a revision change would invalidate the frame lease being prepared.
- `inheritRuntimeStateForReload` copies no GPU state; the new view makes its kit on its first build.

Readers of the kit (`images_`, `materials_`, `paint_`, `verge_`, `buildingKit_`):
- RoadView `buildUnpublished` (chunks, painted materials, decals, verges) and `buildGhost` (candidate): covered by the call in `prepareRebuild`.
- RoadView `draw` with only a ghost change: calls `buildGhost` on the published owner; covered by the call in `draw`.
- RoadView `buildWeather`, `drawPrepared`: film and puddle meshes exist only with a network, so the atlases already exist.
- RoadView `batchStats`, `ownedGpuMemoryStats`: report what exists; empty before the first road.
- GameShoreView `buildUnpublished`: covered by the call in `prepareRebuild`.
- Callers: `engine/view/game/GameView.cpp` and `engine/view/game/GameTerrain.cpp` (prepare/commit and legacy draw), `apps/fps/client.cpp` (legacy `RoadView::draw`), `apps/editor/windows/RoadsWindow.cpp` (`setGhost`), `apps/editor/windows/SceneWindow.cpp` (`batchStats`). All go through `prepareRebuild` or `draw`.

Known costs and behaviour changes:
- The first road, road ghost or shore that appears mid-session costs a one-time generation hitch in that frame. The same holds for the first frame of a map with roads or shores and for the first frame after a reload of such a map.
- A kit allocation failure no longer aborts `init`; it throws from the first `prepareRebuild` that needs the kit (inside the frame transaction, which rolls back). The comment "Prepare BOTH GPU kits before replacing the live map views" in `engine/view/game/GameView.cpp` now describes only the parts left in `init`; GameView was not edited here.
- A warning about an unreadable custom shore texture now appears at the first shore build, not at `init`.

## Verification

Tests in `tests/tests_script_commands.cpp`, next to the existing road and shore GPU tests:
- New `road_and_shore_kits_are_generated_only_for_a_network`: init both views, a map without networks through `prepareRebuild`/`commitRebuild` creates no texture and both views own none; a road network creates the road kit in `prepareRebuild` before its candidate is drawn, and a later rebuild reuses it; a water network does the same for the shore kit; shutdown destroys them.
- Changed `road_view_partial_gpu_kit_retains_ownership_until_idle_recovery` and `shore_view_partial_gpu_kit_retains_ownership_until_idle_recovery`: the texture failure is now injected into the first `prepareRebuild` of a network instead of `init`; the ownership and idle-gated shutdown checks are unchanged.

Windows 11, MSVC (Visual Studio 2022), Release, target `aiverse_tests` at fa6e11a3b0:
- ✅ `aiverse_tests kits_are_generated`: 1 test, 16 checks, 0 failed.
- ✅ `aiverse_tests partial_gpu_kit`: 2 tests, 16 checks, 0 failed.
- ✅ `aiverse_tests road`: 13 tests, 197 checks, 0 failed.
- ✅ `aiverse_tests shore`: 7 tests, 97 checks, 0 failed.
- ✅ `aiverse_tests view`: 48 tests, 646 checks, 0 failed.
- ✅ `aiverse_tests lens`: 40 tests, 469 checks, 0 failed.
- ✅ Whole `aiverse_tests`: 851 tests, 275843 checks, 0 failed.
- ✅ The tests fail on the old engine code (engine sources of this commit reverted, tests kept): the new test fails 5 of 16 checks (textures created at init, both views own kit textures on a map without networks), and both partial-kit tests fail (no failure from `prepareRebuild`).
- ⚪ Linux, macOS, web builds and device timings of this branch: not run.

## Next

- Measure this branch on the web minimum devices (Galaxy S7, iPhone 8) and desktop: first map frame on a map without roads and shores, and on a map with them.
- The Mac quick gate before main.
