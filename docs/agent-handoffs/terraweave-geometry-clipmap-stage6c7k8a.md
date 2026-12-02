# TerraWeave Geometry Clipmap — stage 6c7k8a

Branch: `integration/terraweave-macro-20261130`. Parent: `837f261b6fae01ae81119d356f4ad2a57f2bb1b4`. Keep isolated from main.

## Implementation
- Opt-in actual embedded building capture in WorldScene and the mixed host, with named-owner admission, existing attachment dedup, attachment/presentation revision check, refusal on partial provider failure and unchanged ordinary draw.
- Opt-in actual grass submission before roster seal, with one explicit includeGrass switch threaded through both masked terrain success and all sparse/masked fallbacks. Existing callers default to including grass; only the mixed host that has already submitted it uses false.
- Grass CPU retention before upload and presentation revision; retained opaque static shadow-casting foliage shares the normal bounded CPU caster route. RT-only foliage flag accepted; explicit no-shadow draws skip before unsupported geometry checks. GPU wind/graph/cutout and automatic LOD remain fail-closed.
- Legacy owner contracts unchanged by default. Host remains responsible for complete disjoint source roster, committed building state and immutable resources through submission/GPU completion.

## Files
- engine/world/WorldScene.h
- engine/world/WorldScene.cpp
- engine/world/TerraWeaveLumaWorldCasters.h
- engine/world/TerraWeaveMixedLumaScene.h
- engine/render/TerraWeaveGrassRender.h
- engine/world/TerraWeaveTerrainRuntime.h
- engine/world/TerraWeaveClipmapHybrid.h
- engine/render/LumaModelDrawCasterSource.h
- tests/render/terraweave_mixed_luma_scene_vulkan.cpp
- tests/render/rt_deform_visibility_caster.cpp
- docs/features/terraweave-geometry-clipmap.json
- docs/terrain/geometry-clipmap.md
- docs/luma-native-lighting.md
- skills/world/aiverse-terraweave/SKILL.md

## Verification
- Authored recording regression for RT foliage classification and graph-parameter refusal, and expanded native mixed fixture with real embedded shell submission, duplicate attachment, no-shadow grass, retention lock and partial building-owner refusal. These are authored scenarios, not runtime evidence.
- Full repository build, CTest, catalog, native Metal/Vulkan NOT RUN. No whole-world or native parity claim.

## Next
Support exact selected rigid forest LOD / opaque trees and roots, then graph wind and alpha coverage, Horizon and protected Caverns/custom casters. Complete native integration/acceptance before any production switch.
