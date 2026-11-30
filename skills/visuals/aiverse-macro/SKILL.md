---
name: aiverse-macro
description: Author and integrate MACRO virtual material microgeometry for sand, snow, soil and other granular surfaces; verify bounded deterministic render detail.
---

# MACRO

Read docs/macro.md, docs/features/macro-microgeometry.json and the latest
docs/handoffs/macro-stage*.md. Stage 1 is CPU reference planning only; do not
claim rendered grains, GPU parity or performance from virtual counts.

Use engine/render/Macro.h and the in-tree AIVERSE::macro target.
Supply stable surface IDs, absolute lattice cell origins, immutable profiles
and tangent frames relative to the owning render origin. Use sampleGrain
for reference samples and planView for bounded per-pass region selection.
The host owns the scene budget; regions are disjoint and aggregate fallback
must retain base surface coverage. MACRO never modifies ECS gameplay state.
Use GRANULAR for authoritative loose solids and TerraWeave for canonical soil;
consume owner revisions rather than recreating their state. Renderer3D owns
submission and shading; reuse STRATA, RHI, material/Shader Graph and LENS.
No genre gates. Do not assign each cosmetic grain an Entity.

Run macro_reference and the skill catalog check before claiming a verified CPU
stage. Real Metal/Vulkan draws, captures, mobile/web fallback and native
Studio/MCP integration are separate pending delivery gates. Use KINGSTON for
Mac builds. Record exact SHA, checks and limitations in a separate handoff.
