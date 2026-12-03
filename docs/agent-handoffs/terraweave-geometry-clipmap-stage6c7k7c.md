# TerraWeave Geometry Clipmap — stage 6c7k7c

Branch: `integration/terraweave-macro-20261130`. Parent: `61562c3db33702bab17be1b99ea9dcec963e4cbd`. Implementation: `e039ccbfbad960c263f05e64b968ef576a6ed99f`. Keep isolated from main.

## Implementation
- `drawTerraWeaveWorldWithLumaMixedCasters` opts into the actual WorldScene authored chunk draw. `WorldScene::drawWithLumaMixedCasters` uses the ordinary shared draw implementation, captures each real authored ModelDraw once, requires exact runtime replacement-cell equality and named disjoint owner admission, and preserves ordinary drawing on a roster refusal. Legacy manual source remains supported separately.
- A single deferred masked CPU owner belongs to the roster before seal, with a current-owner predicate. The sealed roster's existing spans never mutate; the exact certified masked route collects the remaining fallback geometry into staged output and charges both the remaining roster budget and the actual publication budget after GPU reservations/clipmap triangles. Mixed roster requests refuse unrelated legacy additionalCasters (including tampered requests); manual nonmixed callers remain unchanged.
- TerrainMutationCoordinator shares the exact canSuppressClipmapPresentation/binary-search predicate between fallback rendering and extraction. Only unsuppressed actual resident visual patches enter the new source; regular replaceable heightfields retain tile tags and protected geometry stays untagged. Collision and terrain tessellation are not regenerated. Terrain patch draw admission checks the canonical single-node/single-primitive geometry and actual retained rigid model route.
- The guard binds world authored resident/replacement generation and exact sorted replacement cells, soil revision, surface epoch, terrain visual publication generation (including adaptive same-soil changes/unload), renderer policy, device/frame/fence through the roster, and presentation origin. A stale/unsupported/over-budget input refuses checked publication; no partial scene BVH. Both source owners and renderer must outlive the synchronous barrier. No implicit ECS changes or production switch.
- Grass, forest/Horizon, water, Caverns, generated buildings and other providers still require explicit disjoint host coverage or non-caster proof; do not capture WorldScene again or also attach the legacy world source. The helper is an opt-in host API, not automatic activation of the full application path.

## Files
- engine/render/LumaSceneCasters.h
- engine/render/LumaMixedCasterRoster.h
- engine/render/GeometryClipmapLumaPublication.h
- engine/render/TerraWeaveTerrainPatchRender.h
- engine/world/WorldScene.h
- engine/world/WorldScene.cpp
- engine/world/TerraWeaveTerrainRuntime.h
- engine/world/TerraWeaveLumaWorldCasters.h
- tests/terraweave_review_fixes_test.cpp
- tests/vivid/vulkan_vertex_override.cpp
- docs/features/terraweave-geometry-clipmap.json
- docs/terrain/geometry-clipmap.md
- docs/luma-native-lighting.md
- skills/world/aiverse-terraweave/SKILL.md

## Verification
- GitHub compare confirmed 1 commit ahead, 0 behind, 14 modified files; branch pointed to implementation SHA before handoff.
- 39 exact source replacements, 13 candidate structural checks and 10 persisted-source/manifest checks succeeded (not runtime tests).
- Recording resident regression authored for 2 real published patches, suppression of one patch before charging triangle budget, regular heightfield tag, rebase/position, atomic insufficient-budget and duplicate-mask refusal, residency generation invalidation. Existing native Vulkan fixture extended for deferred source registration, no eager extraction, remaining budget, immutable CPU prefix and stale owner refusal. NOT RUN.
- Full C++ build, CTest, catalog validation, actual WorldScene+GeometryScene+terrain mixed host and native Metal/Vulkan visual/performance acceptance NOT RUN. No test PASS claim.

## Next
Stage 6c7k7d: explicit full scene host transaction with mixed WorldScene, GeometryScene, dynamic ECS ModelDraw owners and checked masked terrain, including real portable/GPU STRATA tests, cross-view slot budget and complete owner coverage/refusal tests. Keep all other providers explicit; then complete remaining unsupported caster categories and native acceptance before production activation. No main merge.
