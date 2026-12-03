# TerraWeave Geometry Clipmap — stage 6c7k7a

Branch: `integration/terraweave-macro-20261130`. Parent: `7222b571495882aec53d8d84eb9cbac601d2cc5e`. Keep isolated from main.

## Implementation
- Frame-scoped mixed roster, automatic exclusive route selection from actual pre-cull ModelDraws. Prefer checked GPU pose for dedicated deformed sources when available, retained CPU for rigid/retained fallback capability, raw GPU override for unskinned custom streams. Unsupported input rejects the whole roster, never a partial/bind-pose fallback. Validate actual Model::order, LOD/alias/independent-index restrictions, renderer view policy and bounded work (1,048,576 inspected items in addition to the triangle/pose limits).
- Capture wraps real submit once, chains/restores previous tap on exceptions, and leaves ordinary rendering alone. Explicit disjoint owner appenders for complete CPU triangles (including fallback terrain tags) and current complete STRATA cluster receipts. One total triangle budget, posed vertex and batch bounds. No second traversal, mesh or BVH owner.
- Seal requires host certification of full disjoint roster. GeometryClipmapLumaPublicationRequest::bindMixedRoster binds immutable spans to the existing masked route, exact device/frame/fence/scene/revision/rebase, checks identity again before publication. Existing manual callers unchanged.

## Usage
Construct roster with current device, presentation origin, view token, fresh revision, visibility mask, LOD policy, budget and optional borrowed checked RtDeform. Wrap disjoint actual model submissions using captureModelDraws. Append other complete disjoint owners. Seal(true) only once host knows coverage is complete; bind to a fresh mask request with the same view token and receiver. Keep roster and source owners alive through synchronous registration and GPU source lifetime.

## Remaining
Wire GeometryScene actual GPU-selected/portable STRATA and WorldScene/TerraWeave scene owner enumerations into this collector (7b+). Ordinary meshes, custom opaque providers, HLOD/automatic LOD, pooled posed sources, indirect GI and analytical MACRO remain outside automatic coverage. No production switch or main merge. No native parity claim.

## Tests
Extended existing rt_deform_visibility_caster recording fixture with mixed CPU/override/deformation routing, off-camera transforms, budget, sticky refusal, seal, stale stamp and real screen publication on both mock backends. Repository build/CTest, catalog, native Metal/Vulkan NOT RUN.

The selected route and CPU inspection budget are isolated in engine/render/LumaCasterDrawRoute.h. Capture additionally requires exact Renderer3D device identity. The recording fixture also checks the actual mask-request binding and tampered/stale span rejection.

Executed isolated clang++ C++20 -O2 -Wall -Wextra -Werror -pedantic on exact LumaCasterDrawRoute.h (1655 bytes, FNV-1a 1329383966): 740870 route/inspection groups PASS (all 64 route combinations, small two-add budgets, SIZE_MAX and default cap). 52/52 structural checks passed on candidate source and final edits. The existing native Vulkan VIVID fixture now uses the real mixed roster tap, validates one submit / prior tap chaining and consumes actual selected spans, not manually assigned source lists. Native fixture and repository recording fixture NOT RUN. Local repository access remains blocked by DNS (Could not resolve host github.com). Full build, CTest, catalog, native Metal/Vulkan NOT RUN. This is not a whole-world completion or pixel parity claim.
