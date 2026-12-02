# TerraWeave Geometry Clipmap — stage 6c7k7d2b

Branch: `integration/terraweave-macro-20261130`. Parent: `782c131e4cfcefddaf2e163ce3a9e0649daa4634`. Keep isolated from main.

## Implementation
- Introduced LumaCheckedViewDemand, an explicit per-view exact-revision requirement distinct from the existing checked BVH publication guard. The mixed host declares it before any refusal; old ordinary geometry/direct history cannot composite when checked capture fails.
- Conflicting or zero demands fail closed for the whole view. BeginView, resolve and shutdown reset the demand. Existing ordinary callers unchanged; no production switch.
- Early mixed host refusal additionally checks pending terrain and certified surface group state before mixed caster collection or complete STRATA frontier dispatch. Raster fallback and owner submission semantics unchanged.
- Preserved the native combined fixture from 6c7k7d2a and added a real first-view raster refusal regression using a previously published ordinary BVH. Require no Luma dispatch, compositing or history reuse, then fresh checked success.

## Files
- engine/render/LumaCheckedViewDemand.h
- engine/render/LumaWeavePostProcess.h
- engine/world/TerraWeaveMixedLumaScene.h
- tests/render/rt_deform_visibility_caster.cpp
- tests/render/terraweave_mixed_luma_scene_vulkan.cpp
- docs/features/terraweave-geometry-clipmap.json
- docs/terrain/geometry-clipmap.md
- docs/luma-native-lighting.md
- skills/world/aiverse-terraweave/SKILL.md

## Verification
- Authored regression for demand transitions, sticky conflict and view reset, plus driver fixture fallback render. Full repository C++ build, CTest, catalog, native Metal/Vulkan NOT RUN. Local git access confirmed DNS failure. No native success claimed.

## Next
Review and run the combined native fixture; add the Metal driver fixture with portable STRATA and real multi-view LENS scheduling; cover remaining unsupported caster categories. Keep production off.
