# TerraWeave Geometry Clipmap — stage 6c7k10

Parent: `cff010f38f173c8ac03058c192f7a569bce75c8b`. Branch: `integration/terraweave-macro-20261130`.


### Stage 6c7k10 — checked flat-world Caverns visibility integration

The actual native Caverns owner can opt into retained source geometry before opening/staging. The existing shard GeometryScene instances retain the same raster Model bytes, including ordinary and portable STRATA paths. A translation-only non-HLOD GeometryScene draw carries one parent translation through ordinary draw, residency demands, portable selection, GPU frontier transforms and debug output; no world instance or simulation coordinate mutation. Caverns uses these actual committed shards, not a reconstruction from collision or SDF, and refuses catalog-only/external ownership, pending graphics stages, uncommitted edits, closed rim barriers, restore/recovery or stale revisions. Existing ordinary draw remains available. The mixed host gains a CheckedGeometry owner route that claims one composite identity and submits each actual disjoint child once, sharing the existing global roster budget. For a nonzero terrain surface epoch, the host now requires exactly one current typed surface-group proof, not only the old scope boolean. makeCaveLumaSceneOwner binds the identical immutable native rim group and terrain binding, actual committed volume revision/physics leases, soil revision, terrain residency and protected cut-tile classification; only terrain fallback owns surface rim triangles, and volume/collar geometry remains untagged. Existing suppression cannot replace cut tiles with a full heightfield. All proofs are borrowed for one synchronous view; the existing renderer/physics/GPU retirement owners remain authoritative. No independent cave scene or ray solver, no gameplay schema changes, no implicit default-client or planetary activation. Authored recording regression checks composite route shape, exact epoch/soil, duplicate and stale proof, catalog-only refusal, retention policy and signed rebase. Full build, CTest, catalog, native Metal/Vulkan, portal lighting/pixel parity and performance NOT RUN.

## Files
- engine/render/GeometryScene.h
- engine/render/GeometryScene.cpp
- engine/render/TerraWeaveCavernsBatchGeometry.h
- engine/render/TerraWeaveCavernsGpuSwap.h
- engine/render/TerraWeaveCavernsShardGpuHost.h
- engine/world/TerraWeaveCavernsGameplayEditHost.h
- engine/world/TerraWeaveCavernsRuntimeFrame.h
- engine/render/LumaMixedSceneOwners.h
- engine/world/TerraWeaveMixedLumaScene.h
- engine/world/TerraWeaveCavernsLumaSceneOwner.h
- tests/render/rt_deform_visibility_caster.cpp
- docs/features/terraweave-geometry-clipmap.json
- docs/features/terraweave-caverns.json
- docs/terrain/geometry-clipmap.md
- docs/luma-native-lighting.md
- skills/world/aiverse-terraweave/SKILL.md
- skills/world/aiverse-terraweave-caverns/SKILL.md
- docs/terrain/AGENT_HANDOFF.md
- docs/agents/caverns.md
- docs/agent-handoffs/terraweave-geometry-clipmap-stage6c7k10.md

## Native usage
- Before opening the native flat-world Caverns runtime, call `CaveGameplayRuntimeFrame::configureLumaCasterGeometry(true)`. Enable existing terrain retained caster geometry before residency.
- At the real owner barrier use the existing committed rim group and `CaveTerrainSurfaceBinding`; finish the normal surface/volume/physics/navigation transaction first. Build the per-view named owner with `makeCaveLumaSceneOwner(runtime,terrain,&binding)` from `engine/world/TerraWeaveCavernsLumaSceneOwner.h`. A cave-only sealed world without a cut surface can omit the binding.
- Pass the returned owner once into `drawTerraWeaveMixedLumaScene`, with the existing complete-owner proof and `scope.certifiedSurfaceGroup` for a nonzero surface epoch. Do not separately submit the same cave shards. A missing/stale proof refuses checked lighting, preserving ordinary fallback.
- Rebase translates the actual authored GeometryScene float matrices and uses the same translated values for STRATA and raster. This does not upgrade the existing absolute float source precision at extreme world coordinates. No new planetary coordinate route or general HLOD/proxy placement is claimed.

## Verification and limits
Authored regressions only; no full checkout build, native shader compile, CTest, catalog, real cave portal/HDR captures or performance tests. Existing optional gameplay host is not automatically installed in a game; default and planetary Caverns paths remain unchanged. External streamed cave owners require their own certified adapters. The prior 64-owner/65536-triangle limits apply. Current scope is direct Luma visibility, not indirect GI or total cave light/material parity. The checked scene must not be used as evidence of actual cross-owner gameplay readiness.

## Next
Integrate analytical MACRO relief visibility with exact geometry/material ownership and budgets, then close production activation and native acceptance. Verify actual cut-rim/volume shadow rays and protected tile suppression with a live fixture during QA.
