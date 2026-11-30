---
name: aiverse-macro
description: Author and integrate MACRO virtual material microgeometry for sand, snow, soil and other granular surfaces; verify bounded deterministic render detail.
---

# MACRO

Read docs/macro.md, docs/features/macro-microgeometry.json and the latest
docs/handoffs/macro-stage*.md. Current stages are CPU reference planning, normal-height reconstruction, material import and virtual points only; do not
claim rendered grains, GPU parity or performance from virtual counts.

Use engine/render/Macro.h and the in-tree AIVERSE::macro target.
Supply stable surface IDs, absolute lattice cell origins, immutable profiles
and tangent frames relative to the owning render origin. Use sampleGrain
for reference samples and planView for bounded per-pass region selection.
Use planScene for shared per-view root/node/region/cell budgets; the host owns
expansion and GPU budgets. Regions are disjoint and aggregate fallback
must retain base surface coverage. MACRO never modifies ECS gameplay state.
Use GRANULAR for authoritative loose solids and TerraWeave for canonical soil;
consume owner revisions rather than recreating their state. Renderer3D owns
submission and shading; reuse STRATA, RHI, material/Shader Graph and LENS.
No genre gates. Do not assign each cosmetic grain an Entity.

Canonical detail ladder, from finest to coarsest: macro3 -> macro2 -> macro1
-> lod0 -> lod1 -> ... (or macro3 -> macro2 -> macro1 -> strata).
macro1 is the first microgeometry level above base; macro3 is the finest.
Use Region::detailLevel() and detailLevelName(); keep logical tier separate
from backend representation and the existing base mesh LOD/STRATA owner.

Normal-first material modes: normal (periodic least-squares height reconstruction),
normalHeight (explicit linear height), granular (normal relief plus stable grains).
Use Material::macro and existing normalTex/normalScale, not a separate texture owner.
Metric repeat extents and bounded height are mandatory. prepareMaterialRelief is
an import/bake-time reference, never a per-frame solver. See docs/macro.md.

MACRO is meshless: never create a replacement Model, vertex/index mesh or
per-grain Entity. Use buildReliefCells for analytical relief and buildGranularRegion
for stable grain candidates. MacroVirtualPoints.h exposes grain-centred double
precision pointShape, sampleVirtualPoint and bounded planVirtualPoints; internal
quadtree depth is independent of macro1/2/3 and normal texture resolution.
Keep physical detail limits, per-view budgets and base coverage fallback.

Run macro_reference, macro_material, macro_scene, macro_virtual_points and the skill catalog check before claiming a verified CPU
stage. Real Metal/Vulkan draws, captures, mobile/web fallback and native
Studio/MCP integration are separate pending delivery gates. Use KINGSTON for
Mac builds. Record exact SHA, checks and limitations in a separate handoff.
