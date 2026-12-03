# TerraWeave Geometry Clipmap — stage 6c7k12i1

Parent: `1b33d0a434867054f4118f22c67773f03aaee600`. Branch: `integration/terraweave-macro-20261130`.

## Implementation

Stage 6c7k12i1: selected masked terrain MACRO2/MACRO3 checked displaced colour/material/surface receiver group, reusing one canonical main shader depth/hit/normal/pigment source and exact camera/U6/geometry lease; explicit opt-in, ModelDraw displaced receivers and measured pixel parity remain pending.

- Add `geometryClipmapMacroReceiverShaderSource`: both receiver shaders derive from the exact canonical MACRO main variant (normal/height, combined detile/paint/contrast and standalone/anchored grain). Replace only the final RGB/A expression. GLSL retains its original gl_FragDepth write and Metal retains TerrainMacroMainOut with [[depth(any)]]. All other shader bytes, including hit material sampling, grain pigment, normal rotation, projection and ordinary miss fallback, stay unchanged. Terrain is dielectric. No duplicate trace implementation.
- GeometryClipmapGpuRenderer prewarms the existing main MACRO colour pipeline and eight explicit receiver permutations (material/normal, regular/seam, grain-only/relief). The new checked masked path requires the exact current U6/material/geometry/projection lease, direct near material, undisplaced base, HDR16F and both required pipelines before drawing. The existing indexed draw loop, culling, selected transition, U0, U5/U6, atlas and signed height array are reused. Three separate counters report actual encoded displaced receiver draws. Late checked bind/draw failure refuses the group rather than silently choosing ordinary depth. Existing ordinary receivers, optional native/tile replay, ALPH and ray-only ALR3 remain unchanged.
- The actual hybrid publication barrier optionally enables `GeometryClipmapTerrainReliefOptions::displacedReceivers` (default false). It builds U6 with the actual renderer camera view direction/orthographic flag, prewarms the complete group before publishing ALR3, and captures the same lease in all three checked callbacks. Every callback checks the original view projection and camera direction/orthographic policy. The existing checked receiver frame and Luma status/fence rules remain the composition gate.
- No new mesh, persistent points, texture, storage binding or scene owner. Receiver parity scope is the selected masked terrain only; no implicit change to ModelDraw, surviving ordinary fallback, directional sun caster depth, VT/far/residual/displaced base or production settings. This is native source/route parity, not a proof of matching actual rendered pixel depth. If late group encoding refuses, checked lighting is withheld; the existing renderer's partial-draw contract is unchanged.
- Authored regression checks reverse the single final output edit and require byte-identical GLSL/MSL source for all eight variants, validate the actual mock draw ranges/U6/height texture and independent counters including seam, pending shader, projection mismatch and binding/encoding refusal. The actual mixed Vulkan host fixture now opts into both MACRO2 and MACRO3 selected terrain displaced groups and checks all three draw counters, checked composition, source refusal and ordinary recovery with portable/GPU STRATA.

## Verification

Source-level review and branch publication only. Rechecked git access in this container: GitHub host resolution failed. No full repository clone, GLSL compiler or native Metal device available. C++ build, CTest, catalog generation/check, Metal/Vulkan shader compile/dispatch, pixel-depth/normal readback and visual/performance acceptance NOT RUN. The native Vulkan integration and mock regressions are authored, not executed. No measured displaced receiver parity or production activation.

## Next

Implement the ModelDraw displaced receiver variant and matching checked selection policy for MACRO2/MACRO3, then actual native scene/material/surface depth and normal readback parity on Metal/Vulkan. Preserve directional/other shadow caster restrictions, complete residual/fallback provenance as required, run consolidated QA before production.
