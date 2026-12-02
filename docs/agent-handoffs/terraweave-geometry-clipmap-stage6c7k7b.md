# TerraWeave Geometry Clipmap — stage 6c7k7b

Date: 2026-12-01. Branch: `integration/terraweave-macro-20261130`. Parent: `2c7d1a70381890f8611fa8ad78a4fe063f6e256d`. Implementation commit: `d8850a261685e749cb93d40dac3182111f48ee6a`. Keep isolated from main.

## Implementation
- `GeometryScene::drawWithLumaMixedCasters(renderer, roster, origin)` is an explicit disjoint owner route. Reuses the actual scene draw and exact retained/portable CPU capture (including streamed/compacted index receipts); visible layers only. Calls ordinary draw once on success/refusal, propagates genuine raster exceptions and clears capture state. Do not wrap it in the generic ModelDraw tap.
- The accepted actual Vulkan GPU indexed draw route queues source model, staged primitive, metadata key, instance token, actual selected transform and view. No main/sun frustum-selected list is used as the caster roster. After the ordinary scene submission completes, dispatch the existing complete caster frontier on the same existing STRATA selector; retain the resulting current checked GPU batches only. No extra mesh or traversal, no alternate allocator, no readback. Reserve the full logical index archive triangle count per primitive (conservative, may refuse large hierarchical archives). CPU and GPU consume one budget; batch/inspection limits and sticky refusal apply.
- The named owner admission rejects duplicate owner identities, nested capture, stale scene/frame/fence/device/policy and wrong render origin. Up to 64 named owners. `inspectRigidOwnerModel` charges structural visits to the existing shared inspection budget and requires actual Model::order correspondence.
- No production toggle, independent geometry state, ECS change or main merge. Source, staged asset, metadata and selector owners must stay alive and immutable through checked publication and GPU use. Extra GPU dispatches run after the current scene's normal raster registration but share selector capacity with any subsequent draws/views in that frame; multi-view slot pressure and native parity require validation. Unsupported input fails the whole roster, does not replace the ordinary draw. Recursive calls throw as in the original rigid capture.

## Files
- engine/render/GeometryScene.h
- engine/render/GeometryScene.cpp
- engine/render/LumaMixedCasterRoster.h
- tests/render/rt_deform_visibility_caster.cpp
- tests/vivid/vulkan_vertex_override.cpp
- docs/features/terraweave-geometry-clipmap.json
- docs/terrain/geometry-clipmap.md
- docs/luma-native-lighting.md
- skills/world/aiverse-terraweave/SKILL.md

## Verification
- GitHub compare against exact parent confirmed 1 commit ahead, 0 behind, 9 modified files. Confirmed branch points at implementation SHA before writing this handoff.
- 15 exact source replacement checks and eight structural checks during candidate construction succeeded; subsequent persisted-source checks confirmed dispatch after draw, current-owner gate, shared reservation accounting, main-only descriptor enqueue, sticky/stale gate and manifest coverage. These are source checks, not C++ compilation or GPU execution.
- Recording fixture adds shared-budget, explicit-owner refusal and node-order regressions. Native Vulkan VIVID fixture adds duplicate, nested and wrong-origin named-owner checks. These regression sources were authored, NOT RUN.
- Full repository build, CTest, catalog, actual GeometryScene GPU/portable integration test, native Metal/Vulkan and multiview performance/visual acceptance NOT RUN. No test PASS status claimed.

## Next
Stage 6c7k7c: integrate actual WorldScene and TerraWeave fallback owner enumeration into the checked masked route. Avoid registering runtime-replaced heightfield tiles twice; preserve tags and exact current soil/window/mask revision, render origin, renderer policy, one total budget and actual suppression barrier. Handle disjoint vegetation/buildings/custom providers explicitly, not via a second world traversal or incomplete roster certificate. Then add focused real GeometryScene portable and Vulkan GPU source integration acceptance (including off-camera caster, rejection, later-view shared selector budget). HLOD/automatic LOD, partial materials, pooled deformed sources, indirect GI and analytical MACRO remain outside automatic coverage; do not enable production until native gates.
