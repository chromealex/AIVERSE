# TerraWeave Geometry Clipmap — stage 6c7k12h1

Parent: `300c6d225f3f94d0529791e668a6897570f6251b`. Branch: `integration/terraweave-macro-20261130`.

## Implementation

Stage 6c7k12h1: selected terrain MACRO2/MACRO3 CPU ray reference with retained native RG16 height, actual control/phase palette, combined detile/paint/height-contrast field and world-split standalone/anchored grain union. Native terrain ALR2 and displaced receiver integration are not yet enabled.

- Asset owner optionally retains compact logical RG16 bytes from successful terrain relief array uploads, including authored and normal-derived charts. Existing cache leases without the receipt cannot be retroactively certified. Import optionally retains actual direct normalized height mip evidence independently of displacement amplitude; the composed generation is tied to the exact material assets. No readback or new GPU textures.
- CPU diagnostic `TerrainControlMacroRayVisibility` uses current prepared material/U6, near control words, canonical split phase table, exact selected masked triangles (including admitted baked morph/transition geometry), and ordinary remaining scene casters. The existing BVH source permutation identifies only selected terrain rows. The old suppressed tile is removed once by the original collector.
- MACRO2 uses canonical periodic bilinear cell tracing on pure neutral-scale charts; combined detile/rotated/scaled/two-slot fields use the existing bounded combined solver and certified signed slopes. Height contrast requires the same imported direct normalized height generation and uses isotropic ray-cone LOD. Unsupported, near-boundary, incomplete, negative and unresolved detail keeps ordinary base. No camera-derivative or native bit parity claim.
- MACRO3 adds standalone or height-anchored grain intersections on the existing eligible pure flat world X/Z chart, with the actual split U6 cell/phase. Extend the canonical shared analytic solver by a trailing modulo-2^32 cell origin (default zero preserves Model callers). Anchor samples the actual signed chart, cap substrate+grain as a union, retain the complete substrate if candidate budget exhausts. Combined/detile/nonneutral controls retain continuous-only behavior as in the current terrain shaders.
- Limits: existing 65536 BVH triangles, 32 slots, 16 MiB retained signed RG payload, 32 MiB decoded reference, one bounded near atlas and phase table; 64 cells, 128 combined search nodes, 64 grain candidates. No per-ray allocation. Same-frame CPU diagnostic only; no native terrain packet or production activation.
- Recording regression authored for signed bytes, independent contrast evidence, masked fallback, nearest ordinary overlap, Macro2/Macro3 cone fade, pure/composite/standalone and combined paint/height contrast, large modulo grain keys. The general native terrain path must still carry control/phase, palette descriptors and raw source bytes in the ray ABI.

## Verification

Source-level review and branch publication only. Local clone unavailable in this environment (GitHub DNS failure). C++ build, CTest, catalog generation/check, Metal/Vulkan shader compile/dispatch and visual/performance acceptance NOT RUN. Direct near terrain, undisplaced base only; VT/far/residual and specialized fallback MACRO material owners are not certified. CPU reference is not native Luma publication or displaced receiver parity.

## Next

Pack this terrain-specific data into a versioned native mixed visibility packet; implement equivalent Metal/Vulkan terrain traversal for BOTH Macro2 and Macro3, wire the actual selected terrain and fallback material owners, then displaced receiver parity and native/consolidated QA.
