# TerraWeave Geometry Clipmap — stage 6c7k12h3

Parent: `02971fb10fa1dc903f143f03b0804aa8652cd7b1`. Branch: `integration/terraweave-macro-20261130`.

## Implementation

Stage 6c7k12h3: staged Metal ALR3 terrain MACRO2/MACRO3 ray consumer, shared ALR2 height and bounded interval solver, direct contrast/detile and world-split anchored grain union; separate PBR/status permutations and native ray fixture, no live uploader admission.

- Shared Metal BVH source now has an explicit ALR3 terrain variant. Legacy ALPH and ALR2 magic remain distinct; ALR3 accepts their model alpha/grain/height rows in the same tail and handles the dedicated terrain tag. Relative descriptor, control, phase, slot and mip ranges are checked before terrain access. Metal relies on the host's immutable buffer extent (no shader runtime buffer-length query). Unsupported/invalid individual terrain fields preserve base coverage, malformed ALR3 header refuses the query.
- Pure MACRO2 uses existing signed RG16 decoding, bilinear cell/root traversal with 64-cell limit and actual metric/rotated phase. Combined fields use the existing bounded interval state machine (18 monotone steps or 128 visited intervals, stack 24), four detile taps and exact retained normalized repeat bilinear/trilinear contrast mips. One conservative cone footprint; do not average independent depths. Control-cell margins, facing, precision and detailed chart limits gate positive corrections.
- MACRO3 uses world-split modulo-2^32 grain keys, existing seed/jitter/radii, standalone 3x3 or bounded 64-candidate anchored union. Substrate and grains share a total amplitude cap; incomplete grain candidates retain a complete substrate. As with current terrain raster, mixed/detiled/scale-changed surfaces remain continuous only.
- The Metal bounded-search shader text is exposed as a concatenable literal without changing its existing raster string API. ALR3 wire constants move into a lightweight shared C++ header. The ordinary and status-gated ALR3 PBR permutations are authored, but not accepted by a live uploader yet.
- Authored real Metal dispatch/readback fixture using the production BVH source, five variants covering positive height, anchored and standalone grains, opaque overlap, cone fade, boundary/backface, rotated and mixed paint/contrast, oblique bounded search, ALR2 model relief and alpha coexistence, wrong magic and malformed height range. Both actual PBR permutations compile in the native fixture. The wire fixture is intentionally synthetic; the actual CPU packet builder has its separate recording suite. Corrected a heterogeneous `auto` declaration in the previous recording test.

## Verification

Source-level review and branch publication only. Rechecked git access: GitHub host resolution failed. No full repository clone, Metal device or GLSL compiler in this container. C++ build, CTest, catalog generation/check, Metal shader compile/dispatch, visual/performance acceptance NOT RUN. The native fixture is authored, not evidence of parity. No Vulkan ALR3, live terrain ALR3 publication, residual/far/VT or displaced receiver parity yet.

## Next

Port the exact ALR3 traversal to Vulkan and reuse the common fixture; implement checked native sorted/fixed admission through the existing paged/refit owner, then terrain fallback/receiver parity and native/consolidated QA.
