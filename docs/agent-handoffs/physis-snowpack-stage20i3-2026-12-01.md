# PHYSIS / TerraWeave / MACRO Stage 20I3 — dynamic snow-top publication

Base: `999116908a8dcec4fcbf1610493f876c078470ec`. Implementation through `fc670b96c9c6ef942da9d71b554c14a001130d1d`; documentation checkpoint `03d0ce8761aa9e9721f7dd81029c47ea93aec842`. Integration staging: `feature/macro-stage20i3-snow-terrain-20261201`; intended branch `feature/macro-microgeometry-20261130`.

## Delivered
Read committed snow depths from PHYSIS, not VFX. Planar immutable interpolated field and selective live terrain patch/collision/nav updates through existing TerraWeave owners. Planetary canonical corner aliases receive identical radial offsets in an immutable derived Surface, with explicit GameView and existing body-local PlanetTerrainCollision native owner publication. No soil/terrain/snow authority changes, no main merge.

## Architecture / API

- `TerraWeaveSnowLattice.h`, `TerraWeaveSnowHeightField.h`: standalone integer centimetre depth, Q16 cell-centre bilinear interpolation, zero outside coverage, exact global sample at shared tile vertices. Captures validated completed PHYSIS snow depth incl. dormant cells; no SWE-as-depth inference. Dirty changed row runs cover one-cell interpolation halo, bounded 4096 runs before full invalidation. Limits tied to canonical owners; quantization means less than 0.5cm may not alter planar geometry.
- `SnowTerrainBinding::reconcile` and optional trailing native frame/auto driver binding plus stable owner exclusion callback. Geometry equality ignores tick alone. On restore force rebuild all even if same tick, on normal changes queue conservative resident halo intersections; initial opt-in rebuilds all. `TerrainMutationCoordinator::setHeightOverlay` full-height only, mutually exclusive with cut topology, disables adaptive visual LOD while installed. Snow offset applied to the SAME baked substrate vertex heights and collision triangle list through `composeTerrainHeightOverlay`, preserving soil revision. Derived collision path uses existing checked staged SpatialWorld exchange; real GPU idle gate before replacement. Surface epoch separate from soil revision in dirty notifications, rollback coalesces actual pair. Existing Box3D listener consumes the same patch and exposes per-cell epoch; host independently verifies Box3D/GI readiness. `refreshNavMesh` wraps existing Earthworks source with the same continuous frozen offset at nav column centres; not triangle-exact nav contact. Host keeps readers excluded across budgeted updates, groundReady false until pending is drained. Zero snow restores exact base heights; no automatic return to disabled/adaptive mode. No new renderer/physics worlds. WorldScene forest/Horizon/grass and optical material publication remain separate.
- `TerraWeavePlanetSnowSurface.h`: canonical Surface topology shared, sparse offsets derived from incident cell-centre depths, zero for missing cells, 3/4 incident cells per vertex, identical all aliases incl. triple cube corners. Quantized 1/16m radial offset; no claim geometric volume equals exact authoritative snow mass. 8 million source corner copy budget, reject invalid height/radius. Cache identical source and offsets; complete melt returns canonical source pointer. No authoritative GameState/MapGrid mutation.
- `GameView::bindPlanetSnowSurface` reuses existing PlanetRenderer height/chunk invalidation, preserves bound snapshot across normal draw sync and fails closed on stale substrate or quarantined partial sync. Requires explicit exclusive owner barrier and actual GPU idle; changed bodies reject independently detailed terrain, authored detail baseline and cave cuts. Null restores bare ground. Existing detail/LOD/cosmetic flora may not be contact-exact; no automatic native app setup or GameCore movement change.
- `PlanetSnowTerrainPublication` reuses host-owned existing PlanetTerrainCollision/Box3D scene per body, immutable same snapshot for render callback, monotonic transient publication epoch (must be compatible with existing owner revisions), complete pin sets including previously snowy bodies, stable owner identity; retries/quarantine on multi-owner failure, no global native rollback. Host holds all readers/steps until ready and handles world reset. No duplicate overlapping native collision authority. The render callback calls GameView binding at the safe phase.

## Actual verification
- Exact Git blobs `engine/world/TerraWeaveSnowLattice.h` ff1b1e0f195621608fc2ed687719aa6fd2890d61 and `tests/terraweave_snow_lattice_test.cpp` 94c99c12ea1581484d406888ef99b23a2e3e7273 compiled and executed locally on Linux Clang and GCC C++20, -O2 -Wall -Wextra -Werror -pedantic -fsanitize=undefined -fno-sanitize-recover=all. Both PASS, 400000 random points per compiler, 90349 changed points each covered by the dirty halo; exact negative-coordinate centre/edge/zero/melt, malformed/extreme grids, fragmentation fallback. Total 800000 point evaluations. Not a full engine build.
- 20 source/identity checks PASS (exact blobs, committed field, selective invalidation/owner/exclusion, triangle and collision path, idle gate, dirty epochs, nav and driver, planet corner aliases and source identity, stale/detail/cave guards, native collision publication/readiness, fixture and CMake wiring). Canonical PHYSIS and Surface files unchanged in diff.
- Authored regression cases: `terraweave_review_fixes` native mock-RHI plus real SpatialWorld casts, selective far tile retention, adjacent seam, idle refusal, melt, force restore and epoch; `physis_planet_snowpack` canonical alias/radial copy/melt; optional `terraweave_planet_snow_collision` real Box3D raycast, same-body changed handle/unchanged face, retry and restore (renderer callback is a test oracle only). These native tests, full CMake/engine build, Mac/Metal/Vulkan/Box3D/GameView/Studio, catalog, actual visual/performance acceptance **NOT RUN**.
- Reproduce standalone: `clang++ -I. -std=c++20 -O2 -Wall -Wextra -Werror -pedantic -fsanitize=undefined -fno-sanitize-recover=all tests/terraweave_snow_lattice_test.cpp -o /tmp/snow-lattice && /tmp/snow-lattice`; repeat with g++. Existing external Mac build: targets aiverse_terraweave_snow_lattice_test, aiverse_terraweave_review_fixes_test, aiverse_physis_planet_snowpack_test and (if AIVERSE_ENABLE_PHYSICS=ON) aiverse_terraweave_planet_snow_collision_test. ctest -R '^(terraweave_snow_lattice|terraweave_review_fixes|physis_planet_snowpack|terraweave_planet_snow_collision)$'.

## Known gaps / next stage
This is opt-in native API wiring, not a tested live game scene or renderer screenshot. GPU idle waits and per-derived-tile SpatialWorld staging are correctness-first, unprofiled and unsuitable for high-frequency microdeformation without optimization. Independent detail surfaces/cave cuts deliberately rejected; adaptive visual LOD temporarily disabled in planar mode. Planet coarse mesh quantization, collision pin budgets and geometric smoothing differ from exact authoritative volume; no physical snow contact solver, pressure/footstep/vehicle tracks, material masks, foliage snow burial, or acknowledged NEREID meltwater delivery. Stage 20I4: deterministic pressure/contact compaction and footprint/tracks on plane and planet, sparse local detail patches; then real material/LOD and meltwater owner routing. No main merge.

## Changed paths
- `CMakeLists.txt`
- `docs/macro.md`
- `docs/physis.md`
- `docs/terrain/TERRAWEAVE.md`
- `docs/world-processes-planet-compatibility.md`
- `engine/render/TerraWeaveTerrainPatchRender.h`
- `engine/view/game/GamePlanetView.cpp`
- `engine/view/game/GameView.h`
- `engine/world/TerraWeaveBox3DTerrain.h`
- `engine/world/TerraWeaveNativeDriver.h`
- `engine/world/TerraWeaveNavMeshBridge.h`
- `engine/world/TerraWeavePlanetSnowSurface.h`
- `engine/world/TerraWeaveSnowHeightField.h`
- `engine/world/TerraWeaveSnowLattice.h`
- `engine/world/TerraWeaveSnowTerrainBinding.h`
- `engine/world/TerraWeaveTerrainPatch.h`
- `engine/world/TerraWeaveTerrainRuntime.h`
- `libraries/include/aiverselib/world/PlanetSnowTerrainPublication.h`
- `skills/visuals/aiverse-macro/SKILL.md`
- `skills/world/aiverse-physis/SKILL.md`
- `skills/world/aiverse-planets/SKILL.md`
- `skills/world/aiverse-terraweave/SKILL.md`
- `tests/physis_planet_snowpack_test.cpp`
- `tests/terraweave_planet_snow_collision_test.cpp`
- `tests/terraweave_review_fixes_test.cpp`
- `tests/terraweave_snow_lattice_test.cpp`
- `docs/features/macro-microgeometry.json`
- `docs/agent-handoffs/physis-snowpack-stage20i3-2026-12-01.md`
- `docs/handoffs/macro-stage20i3-snow-terrain-2026-12-01.md`

## Finalization
Exact Clang/GCC oracle binaries rerun successfully (400000 sample pairs and 90349 covered changed points each). Repeated 19 focused readback checks PASS; no PHYSIS/canonical Surface source changes. Native CTest and live GameView/Box3D/GPU/Studio validation remain NOT RUN. Duplicate parallel-finalization manifest notes consolidated.
