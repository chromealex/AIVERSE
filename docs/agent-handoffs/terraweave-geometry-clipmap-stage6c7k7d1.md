# TerraWeave Geometry Clipmap — stage 6c7k7d1

Branch: `integration/terraweave-macro-20261130`. Parent: `9deb05a636c60d23e9d56fa540f8b1e68d254663`. Keep isolated from main.

## Implementation
- Synchronous opt-in scene host API combines the existing WorldScene authored draw + deferred mask owner, actual GeometryScene mixed owner, named universal ModelDraw/explicit/non-caster providers and the existing sparse masked publication barrier. It does not duplicate scene traversal, mesh, ECS or BVH ownership.
- Bounded unique owner plan is validated before any draw. Invalid plan returns submitted=false. A valid plan draws each ordinary owner exactly once even when diagnostic capture fails; genuine raster exceptions propagate. Host proof is required, including embedded/absent providers and immutable GeometryScene generation. Per-owner pure current predicates and the view-wide proof are checked at seal, request binding and publication; stale/refused coverage cannot publish a partial roster.
- ECS owner factory borrows the existing hierarchy-derived submission/resolver/stable-key callbacks; derives whole-metre rebase from the host cell origin. One view/scene/revision, original triangle/inspection/selector budgets; GPU acceptance still status-gated by existing implementation.

## Files
- engine/render/LumaMixedSceneOwners.h
- engine/world/TerraWeaveMixedLumaScene.h
- engine/render/LumaMixedCasterRoster.h
- engine/render/GeometryClipmapLumaPublication.h
- engine/render/EcsLumaModelRender.h
- tests/render/rt_deform_visibility_caster.cpp
- tests/vivid/vulkan_vertex_override.cpp
- docs/features/terraweave-geometry-clipmap.json
- docs/terrain/geometry-clipmap.md
- docs/luma-native-lighting.md
- skills/world/aiverse-terraweave/SKILL.md

## Verification and limits
- Authored recording regression for duplicate/reserved identities, explicit receipt validation, missing/current proof, stale bound request and exactly-once named refusal; native Vulkan fixture now exercises actual named ModelDraw submission. These C++ fixtures NOT RUN. No C++ compile, CTest, catalog or native GPU acceptance claimed.
- This is an explicit host API, not automatic client/production activation. External callbacks must submit the exact disjoint owner and stay immutable, with GPU resources retained through completion. Existing unsupported material/LOD/custom/vegetation/Caverns/analytical MACRO and indirect GI limitations remain. The host still certifies embedded owners; arbitrary callbacks are not an automatic coverage proof.

## Next
Stage 6c7k7d2: actual combined host integration acceptance with loaded WorldScene, prepared GeometryScene portable and Vulkan GPU STRATA sources, dynamic ECS ModelDraw, checked terrain mask, off-camera casters, incomplete/stale/over-budget fallback and later-view selector slot pressure. Then complete unsupported categories and native Metal/Vulkan parity before any production switch.
