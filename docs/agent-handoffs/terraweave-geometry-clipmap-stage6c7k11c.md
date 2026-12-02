# TerraWeave Geometry Clipmap — stage 6c7k11c

Parent: `399529f9ea7b48e65c95b3f5d45ed3bbea98b245`. Branch: `integration/terraweave-macro-20261130`.

## Implementation

Stage 6c7k11c: explicit masked baked morph R32F publication shares exact uploaded heights with Luma and selected-surface CPU readers; ordinary native shader morph remains strict, full host activation/native acceptance pending.

- New optional `GeometryClipmapBakedMorphSettings` parameter on the existing GPU owner prepare call: positive mask tile span and nonzero spatial morph width.
- Full canonical batch only; one bounded immutable CPU R32F copy per live baked view. All levels evaluate the shared CPU reference against original canonical pages, not already-baked parent layers.
- Upload existing texture, preserve original topology, fence/lease lifetime and transfer-failure isolation. Mode changes force full refresh; shader receives zero morph width on every masked pass. No new GPU binding or mesh.
- Exact mask width/span required; reject displacement, transition mesh, unmasked submissions and stale caster source. Conservative atlas-wide cull and MACRO replay demand height bound (may overdraw vertically).
- Existing checked Luma collector and selected triangle visitor use the uploaded height receipt; invariant/native reference rules remain unchanged without the bake. This proves shared height bytes by construction, not native shader vertex positions/pixel parity.
- Authored mock RHI regression checks actual uploaded bytes, distinct cache modes, budget, mask refusal, draw uniform suppression, Luma/visitor height equality, stale receipt, failed mode-switch upload and full ordinary recovery.

## Verification

Source-level review and exact branch publication only. Local clone unavailable (GitHub DNS failure). C++ build, CTest, skill catalog generate/check, native Metal/Vulkan, visual and performance acceptance NOT RUN. No production activation; no host configuration change.

## Next

Wire the optional bake into the actual masked host prepass after mask selection (including imported material route), run native parity and failure/recovery acceptance, then continue continuous/composite MACRO relief rays, terrain palette provenance and displaced receiver parity.
