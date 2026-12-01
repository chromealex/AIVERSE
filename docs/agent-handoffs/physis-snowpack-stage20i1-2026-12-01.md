# PHYSIS / MACRO Stage 20I1 — authoritative snowpack and consumer bridges

Base: `972e7a4019f969f9bd1137cefe5b0f79b7f37446`; implementation and final grid guards through `1f2154d40273b339b725dcc01d9d814c0b958506`. Intended integration branch: `feature/macro-microgeometry-20261130`. No main merge.

## Delivered
Opt-in calibrated-rate fixed-point snow column reference and PHYSIS native planar grid adapter. Existing Surface.snowpack retains sole ownership of metres of SWE. A separate SnowpackLayer stores physical depth, rate carries, tick-stamped accepted/rejected snowfall and actual melted SWE. One PHYSIS tick updates snow once, independent of render/cameras/particles. Cold snow wind transport uses frozen donor columns, deterministic cardinal destination and capacity contention, with closed dormant/outer edges and exact mass conservation between equal-area cells. Compaction changes geometrical height without changing SWE. Separate component/resource persistence opt-in, staged load validation, strict planar map authoring, read-only TerraWeave and MACRO adapters.

## Architecture / API
- `engine/physis/PhysisSnowpack.h`: topology-neutral bounded local column and equal-area transfer primitive; Q47.16, integer mm/hour, rational carries preserve sub-quantum increments at high tick rates. Defaults 8 mm/h snowfall SWE, 2 mm/h/positive degree melt, 1 mm/h physical compaction, 15 mm/h drift; density 120..600 permille relative to water, wind thresholds 5..20 m/s. Authored bounds 1..1000 Hz, rates 0..100000, density 50..900 with packed > fresh, wind full <=100. Max 10m SWE per cell, max 262144 cells. Pure kernel expects validated configuration and bounded inputs. This is a degree-day and density proxy, not physical thermodynamics.
- `initializeSnowpack`, `advanceSnowpack`, `snowSurfaceAt`: native World component/resource opt-in before tick 1. Surface legacy snow branch disabled only when advanced resource is present. Existing wetness/ice/atmosphere and material freezing point remain; legacy snow accumulation/melt coefficients are replaced by the new model when enabled. Snapshot all active donor columns, plan outgoing once per donor and apply to the bounded destination; no incoming cascade. Deterministic row-major ordering. Serial transient full-grid work vector per tick (performance not measured). Active chunk mask respected; dormant layer has its old geometry, current-tick melt zero. No mutation by render systems. Existing Surface layout unchanged.
- `InstallOptions::enableSnowpack`, `SnowpackConfig`, `physis.snowpack` map block requires topology "plane"; native install uses simulation.tickRate(). Existing maps and default save manifests unchanged when opt-in off. Version-1 `physis.snowpack_layer` component and `physis.snowpack_state` resource, restore validator for exact config/tick/column consistency. No automatic old-save migration.
- `TerraWeaveSnowBridge.h`: owner-supplied substrate height in signed cm + physical snow depth in Fixed metres; preserves substrate. Negative coordinates converted explicitly. `MacroSnowpackBridge.h`: copy immutable authored active compatible profile; dynamic single snow coating, nominal coverage defaults full at 2cm, thickness capped at 5cm, patch scale 5cm. Zero snow restores base. Refuse Off/active slab for nonzero snow. Geometry depth and optical thickness are separate. No automatic host render material or terrain mesh/collider installation.
- Melt output is actual SWE removed in one committed tick; NEREID water-body/runoff authority untouched. No durable melt delivery queue; host must consume the tick once if implementing water coupling.

## Verification actually run
- Exact Git blobs: Fixed.h b2be0a7ffdeacd730d0c61c1bbb1abdd8c22cdb6; PhysisSnowpack.h ce4179e70be841934d5c5fff480c931fd9d37f2b; tests/physis_snowpack_model_test.cpp 37e366b04cacdd750f88399c5c2aaeebea705a50.
- Linux Clang C++20, -O2 -Wall -Wextra -Werror -pedantic -fsanitize=undefined -DNDEBUG, with and without AIVERSE_FORCE_PORTABLE_MUL. Both PASS; same output: 20/60 Hz hour equality, SWE raw=524 depth raw=4367; 160000 randomized columns, exact conservation; drift=40895682 rejected=83263152 (raw SWE sums). Retained header-only model oracle registered as physis_snowpack_model.
- 15 source/identity checks PASS, including unchanged legacy Surface fields, guarded single SWE owner, frozen transport, persistence/map guards, adapters, CMake targets and exact tested file hashes.
- Authored but NOT RUN: physis_snowpack native ECS/grid/persistence/COW/streaming/map/bridge regression; full engine build, CMake CTest, Mac native tests, Studio, catalog, render and geometry acceptance. No measured performance or planet claim.
- Reproduce standalone from repo root: `clang++ -I. -std=c++20 -O2 -Wall -Wextra -Werror -pedantic -fsanitize=undefined -DNDEBUG tests/physis_snowpack_model_test.cpp -o /tmp/physis-snowpack-model && /tmp/physis-snowpack-model`; repeat with `-DAIVERSE_FORCE_PORTABLE_MUL`. Mac native external build: build targets `aiverse_physis_snowpack_model_test`, `aiverse_physis_snowpack_test`, then ctest -R '^(physis_snowpack|physis_snowpack_model|physis_core|physis_environment|physis_integration|physis_project_config|physis_streaming)$'.

## Known gaps / next stage
20I2: canonical body/face-aware planar/planet snow transport with unequal-area volume conservation and seam-safe neighbors. Then live host TerraWeave snow overlay/heightfield and collider dirty publication, pressure/footstep/vehicle compaction, snow material masks and NEREID meltwater delivery contract. Existing planar solver explicitly rejects authored planet topology; no XZ projection workaround. Wind currently uses PHYSIS atmospheric horizontal component, not local shelter/storm samples, terrain shelter or avalanche/sublimation. Native per-tick allocation and scaling need profiling. Keep authority out of SpectraFX/MACRO.

## Changed paths
- `engine/physis/PhysisSnowpack.h`
- `engine/physis/Physis.h`
- `engine/physis/PhysisIntegration.h`
- `engine/physis/PhysisProjectConfig.h`
- `engine/world/TerraWeaveSnowBridge.h`
- `engine/render/MacroSnowpackBridge.h`
- `tests/physis_snowpack_test.cpp`
- `tests/physis_snowpack_model_test.cpp`
- `CMakeLists.txt`
- `docs/physis.md`
- `docs/macro.md`
- `docs/terrain/TERRAWEAVE.md`
- `skills/world/aiverse-physis/SKILL.md`
- `skills/visuals/aiverse-macro/SKILL.md`
- `skills/world/aiverse-terraweave/SKILL.md`
- `docs/features/macro-microgeometry.json`
- `docs/agent-handoffs/physis-snowpack-stage20i1-2026-12-01.md`
- `docs/handoffs/macro-stage20i1-snowpack-2026-12-01.md`

## Finalization update
Guarded invalid grid cell size, dimensions and coordinate extents before snowpack sampling/advancement and save restoration. Added native invalid-grid regression (NOT RUN). Re-ran exact standalone numerical oracle with Clang C++20 -O2 -Wall -Wextra -Werror -pedantic -fsanitize=undefined -fno-sanitize-recover=all, both native and portable Fixed multiplication: PASS; identical 20/60 Hz hour equality, SWE raw=524 depth raw=4367, 160000 randomized columns per variant, exact integer mass conservation, drift=40895682 rejected=83263152. No full engine or live renderer acceptance executed. No owner branch or main merge.
