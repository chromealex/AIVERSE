# PHYSIS / MACRO snow — Stage 20I5A
Date: 2026-12-02
Base: 23728637464783e2a2706a2bce484a04874ddb74 (20I4).
Implementation checkpoint: 11c99bd30c8da4eb21a6286a84685f23140c5b41.
Integration target: feature/macro-microgeometry-20261130. Do not merge to main before native acceptance.

## Implemented
- Read existing Box3D body contact manifolds after the physics step, not a second scene or an estimated collision solver. Read totalNormalImpulse accumulated by the solver, orient ground-to-source normal and project onto local snow up. Explicit ground-collider predicate, live non-sensor contacts, finite values, separation tolerance, positive support, awake dynamic source, matching scene and climate/contact tick and tick rate. Sleeping cached impulses are not reused.
- Convert quantized micro N*s to integer mN once at the native single-authority boundary. Group points per canonical snow site; allocate the authored effective contact area once across occupied bins by load with capacity bounds, then stable residual allocation. Report actual covered area. Bounded source/contact/point/bin/sample counts. Plane and expected-body planetary resolvers; existing grounded CharacterState support accepts an explicit caller-supplied normal force, not a fabricated gait or solver impulse. Publish recorded quantized SnowLoadContact samples through existing ECS slots. Native handles stay outside persisted ECS; no new snow mass owner or schema.
- Shared depth-to-coating conversion in MacroSnowDepthCoating.h, reused by MacroSnowpackBridge.h. Planar immutable snow height offset now also supplies centimetre samples at actual terrain vertices. Classify original triangles into at most six 0–5 cm material buckets with the original diagonal. Emit each triangle once. Compatible active normal-mapped opaque MACRO materials retain their authored profile plus snow coating; ordinary opaque PBR has an approximate untextured factor variant. Ineligible shader graph, transparent, slab and team materials remain unchanged. Dry restores the original material; uniform flat tiles retain indexed geometry. No collision/geometry authority duplication.
- Existing native terrain runtime and binding opt in to snow appearance, optional material provider, and grass burial. Grass roots remain at original substrate; conservatively fully buried blades/heads are omitted in the existing LOD generator. Partially buried blades rely on terrain occlusion. Preserve fire/wind and authoritative grass coverage. Dirty bounds select intersecting patches; zero snow restores visible blades from source coverage. Real idle wait before retiring replaced grass buffers when no retirement queue is available.

## Native usage contract
Host explicitly selects supported dynamic bodies, real ground handles, authored effective contact area and planar or expected-body site resolver. Invoke after Scene step and PHYSIS climate update, before SnowLoadContact compaction and collider replacement; enforce single-authority physics on native publication. For deterministic replay/replication record the quantized samples, not native floating-point manifolds. Character motor support uses its real grounded flag/ground owner plus caller-supplied support load. Native terrain material provider is optional; the ordinary driver remains compatible. No automatic application setup is included.

## Changed implementation and tests
- engine/physics/PhysisSnowBox3D.h
- engine/physis/PhysisSnowNativeLoad.h
- engine/render/MacroSnowDepthCoating.h
- engine/render/MacroSnowpackBridge.h
- engine/render/TerraWeaveGrassRender.h
- engine/render/TerraWeaveSnowVisualPolicy.h
- engine/render/TerraWeaveTerrainPatchRender.h
- engine/world/TerraWeaveNativeDriver.h
- engine/world/TerraWeaveSnowTerrainBinding.h
- engine/world/TerraWeaveTerrainPatch.h
- engine/world/TerraWeaveTerrainRuntime.h
- tests/physis_snow_native_policy_test.cpp
- tests/physis_snow_box3d_test.cpp
- tests/terraweave_review_fixes_test.cpp
- CMakeLists.txt
Documentation and skill updates: docs/macro.md, docs/physis.md, docs/terrain/TERRAWEAVE.md, docs/world-processes-planet-compatibility.md; physics, macro, physis and terraweave skills; docs/features/macro-microgeometry.json.

## Executed verification
Exact standalone C++20 policy and test sources, including existing Fixed dependencies, compiled with Clang and GCC -O2 -Wall -Wextra -Werror -pedantic -fsanitize=undefined -fno-sanitize-recover=all; GCC used -DAIVERSE_FORCE_PORTABLE_MUL. Both executed successfully and printed identical:
```
Snow native policy PASS: 100000 area allocations, 1649666 bins, 91785 clipped; 2848500 triangle buckets; load units and grass burial
```
Each run includes constant-load unit conversion at 20/60/240/1000 Hz, bounded area allocation, terrain diagonal/bucket classification, and grass burial/invalid input policy.
Exact Git blobs: PhysisSnowNativeLoad.h 37672edf53190c1a28b8d99051f2122dc890c88d; TerraWeaveSnowVisualPolicy.h dd5c3724f9f2ee3100ac8f1d50e0d32fc7428177; physis_snow_native_policy_test.cpp c7a0964e9361f8b9c9fbec5b5faa15998604868f.
20 focused source/identity checks PASS.

## Native gates NOT RUN
Optional real Box3D fixture authors a static support proxy and awake dynamic body across 120 ticks, measured contact/whitelist/tick rejection, unchanged snow mass and motor support gate. TerraWeave review fixture authors CPU/model variant grouping, compatible normal-map coating, dry restoration and grass burial/restore. Neither native fixture nor full engine build, CTest, Metal/Vulkan, Studio, skill catalog, real scene/performance tests has been executed in this stage. No claim of native compilation or rendering success.
Suggested targets for configured native build: aiverse_physis_snow_native_policy_test, aiverse_physis_snow_box3d_test (AIVERSE::physics required), aiverse_terraweave_review_fixes_test. Run corresponding CTest filters and the existing snow regressions after native build.

## Limits / next stage
This is 20I5A, not completion of 20I5. Contact footprint area is authored, not solver-measured. Sleeping contacts are excluded; persistent sleeping weight needs a fresh explicit policy. Planet site routing is present but planet fine track geometry, across-seam footprint reconstruction and live planet optical materials remain. No automatic fine adaptive tessellation, trees/canopies or snow mortality. Plan 20I5B: bounded camera-independent physical fine tiles and seam-aware reconstruction of the same terrain/collider surface, visual LOD and planet optical integration; then vegetation/canopy and NEREID meltwater delivery through existing authority.
