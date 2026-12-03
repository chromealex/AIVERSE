# PHYSIS / MACRO Stage 20I2 — canonical unequal-area planetary snow

Base: `e0fc050ecf08faf9fa4f246c16743cf54ef834ad`. Implementation through `91436d7b15e8deba542972c7c66974a6fec15d8b`. Integration staging: `feature/macro-stage20i2-planet-snow-20261201`; intended branch `feature/macro-microgeometry-20261130`.

## Delivered
A separate explicitly installed planetary PHYSIS snow authority using existing canonical Surface/CubeSphere geometry, stable body/face/x/y keys, exact quantized water volume, bulk volume and rational local rate carries. Plane and planet paths are never both advanced on the same PHYSIS World; old planar files/schemas unchanged. No cross-body transfer; sparse missing edges closed. Radial terrain sample and existing MACRO coating adapter consume committed state only.

## Architecture / API
- `PhysisAreaSnowpack.h`: area cm², water and bulk units cm² × Q47.16 metres (1/(10000 × 65536) m³). Water is the sole conserved volume ledger; bulk changes through compaction and density normalization. Local snow/melt/drift/compaction uses existing PHYSIS rate and bounded temperature/density policies; exact integer transfer even below one SWE depth quantum. Portable proportional multiply/divide handles full uint64 inputs without overflow. Quantized volume conservation, not a thermodynamic or avalanche solver.
- `PhysisPlanetSnowBridge.h`: sparse opt-in seeds by stable body/face/x/y. Compute area from two canonical reference-radius shell chord triangles with mm-rounded vertices and cm² quantization; approximate area (not curved/slope area), stable under terrain changes. Reference radius <=1500 simulation metres, 1..4096 cells, positive area <=1e11 cm²/cell and <=1e12 cm² total, 10m SWE cap. Reject invalid topology/radius/face bounds/star/duplicate keys. Weather provider receives canonical cell, ground/up and completed tick, supplies matching stamped key and normalized snowfall/temperature/freezing point/body-local wind. Optional `readMappedPlanetSnowWeather` validates explicitly mapped committed active PHYSIS climate source, with body wind supplied by native host. No automatic planar lookup or new climate solver. Cardinal seam neighbors from Surface, tangent wind projection, positive best edge with stable tie, frozen donor budget, bounded receiver capacity, deterministic canonical order. Exact receipt after=before+accepted-melted. Candidate World publication only after all inputs and ledger validate. No rollback of other earlier systems if the host rejects.
- `PhysisPlanetSnowIntegration.h`: native `installPlanetSnowpack` called during setup after canonical surface/weather producers, explicit Surface/Weather callbacks, actual Simulation tick rate, completed tick=sim.tick()+1. Register v1 `physis.planet_snow_cell` and `physis.planet_snowpack_state`; staged load validates authored sparse keys/config/cell area and topology. Scheduler refuses mismatched tick. Immutable provider config not serialized. No automatic map installation, existing planar map block continues refusing planets. Native callback must not mutate external state.
- `samplePlanetSnowpack`: read-only cell-centre ground/up/snowTop, rounded SWE/depth, exact water/melt volume. `TerraWeavePlanetSnowBridge.h`: explicitly provided grounded point must match the snow cell and body; sample live canonical substrate and radial height. Existing `applySnowpackCoating` consumes the snow sample. No terrain-corner modification, mesh or collider publication, physical ice optics, or NEREID water-body mutation.

## Verification actually run
- Exact blobs: Fixed.h b2be0a7ffdeacd730d0c61c1bbb1abdd8c22cdb6; PhysisSnowpack.h ce4179e70be841934d5c5fff480c931fd9d37f2b; PhysisAreaSnowpack.h c86b0d5ea6330bf58fce0f22da42c10bf057277a; tests/physis_area_snowpack_test.cpp 04a8f4ac50ec20df681d0ce946d0969d46c42d1f.
- Linux Clang C++20 -O2 -Wall -Wextra -Werror -pedantic -fsanitize=undefined -fno-sanitize-recover=all, default and AIVERSE_FORCE_PORTABLE_MUL. Both PASS: 20/60 Hz hour parity, water=646913108 bulk=5390942567; 160000 randomized columns each, exact water conservation, sub-quantum melt, compaction; 100000 full-width proportion checks each against native unsigned 128-bit reference. Total 320000 random column updates and 200000 integer ratio comparisons. Fixed a type-deduction issue in test before the successful runs. Exact test blob verified after publishing.
- 15 source/identity checks PASS, including unchanged five planar core files, exact tested hashes, canonical topology/seam isolation, frozen ledger, staged writes, persistence/provider guards, radial adapter, CTest wiring.
- Authored `physis_planet_snowpack` test uses actual Sphere.cpp/Surface.cpp and native Simulation for all six faces, reciprocal seams, unequal area, two bodies, rejection of star/duplicates/wrong site/stale tick, no cascade, radial sample after terrain edit, COW/replay/save/restore and explicit PHYSIS source mapping. Native test, full engine/CMake CTest, Mac/Metal/Vulkan, Studio, catalog, live geometry/visual/performance **NOT RUN**.
- Reproduce standalone: `clang++ -I. -std=c++20 -O2 -Wall -Wextra -Werror -pedantic -fsanitize=undefined -fno-sanitize-recover=all tests/physis_area_snowpack_test.cpp -o /tmp/physis-area-snowpack && /tmp/physis-area-snowpack`; repeat with `-DAIVERSE_FORCE_PORTABLE_MUL`. Native external build targets `aiverse_physis_area_snowpack_test`, `aiverse_physis_planet_snowpack_test`, `aiverse_physis_snowpack_test`, `aiverse_physis_snowpack_model_test`, then ctest -R '^(physis_area_snowpack|physis_planet_snowpack|physis_snowpack|physis_snowpack_model)$'.

## Known gaps and next
Explicit sparse native host opt-in and weather mapping only, not a complete planetary atmosphere or map/Studio authoring integration. Reference chordal area approximates sphere curvature; quantized mm/cell area and volume bounds limit resolutions. World staging and repeated planning not performance-profiled. Stage 20I3: live snow-top overlay geometry and collider/dirty publication through canonical terrain owner, seam-safe interpolation, then contact compaction/tracks and acknowledged exact meltwater delivery through NEREID. No main merge.

## Changed paths
- `CMakeLists.txt`
- `docs/macro.md`
- `docs/physis.md`
- `docs/terrain/TERRAWEAVE.md`
- `docs/world-processes-planet-compatibility.md`
- `engine/physis/PhysisAreaSnowpack.h`
- `engine/world/PhysisPlanetSnowBridge.h`
- `engine/world/PhysisPlanetSnowIntegration.h`
- `engine/world/TerraWeavePlanetSnowBridge.h`
- `skills/visuals/aiverse-macro/SKILL.md`
- `skills/world/aiverse-physis/SKILL.md`
- `skills/world/aiverse-planets/SKILL.md`
- `skills/world/aiverse-terraweave/SKILL.md`
- `tests/physis_area_snowpack_test.cpp`
- `tests/physis_planet_snowpack_test.cpp`
- `docs/features/macro-microgeometry.json`
- `docs/agent-handoffs/physis-snowpack-stage20i2-2026-12-01.md`
- `docs/handoffs/macro-stage20i2-planet-snow-2026-12-01.md`
