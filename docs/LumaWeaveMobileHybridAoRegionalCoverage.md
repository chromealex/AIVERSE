# LumaWeave — bounded receiver coverage contract
Base 144e5fd758133066bf3de9ea2f3a09d7f266e286. Implementation stage; QA deferred.

HybridAoReceiverRegion is a strict horizontal receiver column in render-space metres with a producer-only conservative halo. The full-scene default remains unchanged. The automatic capture and GPU snapshot carry the exact same region, and deferred PBR requires equality before publication. Raw receivers outside the column generate invalid rays; the HDR composite also refuses full-resolution receivers and every low-resolution reconstruction tap outside the column. This preserves prior indirect/direct/alpha outside coverage without renormalizing missing taps. Both Metal and portable GLSL use the same comparisons. Receiver uniform ABI is 128 bytes, composite 144 bytes; these are uniform buffers, not Vulkan push constants. Regional views are software-only opaque, without history or custom-source declarations. No shader-side clipping of potentially relevant occluders. Halo includes radius, bias, epsilon, distance/bounds error and boundary slack; it does not replace the authored numerical certificate.

The producer must prove all geometry in the expanded column, not merely camera-visible or resident geometry. This commit supplies the common runtime contract; the following WorldScene stage supplies and revalidates the actual residency proof. No public authored path opens a region by itself. Physical shader/ABI, boundary/low-resolution and coverage acceptance remain deferred. No tests run, no main merge.

## WorldScene producer integration

The next stage opens an optional camera-focus-aligned receiver window only if
complete finite residency failed and regionalWorld=true, alpha=opaque and
customSourcesCertified=false. regionHalfExtent is a validated integer in
1..4096 m, default 32. The streamedWorld manifest must explicitly declare
regionalAoBoundsCertified=true; this certifies that unloaded rigid authored
models obey meshOverhang just like the decoded models checked by prepare().
Unknown or unverified assets cannot be treated as empty space.

WorldScene checks all authored cell bounds intersecting the receiver window
expanded by the ray halo and meshOverhang in X/Z, inclusive at boundaries,
using the sorted manifest index. Every contributing cell must be in the
published resident map. Missing/evicted cells refuse the region. All resident
model primitives are still counted against the remaining view allowance,
and submitted normally, including off-camera geometry. No forced loading
or mutation of streaming, physics, ECS or terrain. The draw entry point
revalidates the current capture region and origin. Independent forest,
horizon, building, dynamic-ground, water/flood and cascade producers retain
their existing refusal. Existing complete finite world behavior remains
the default. GameClient diagnostics expose regionalCoverage and bounds.

The authoring bridge and Studio controls include the new settings; skill
instructions are updated. The regional contract is intentionally narrower
than arbitrary TerraWeave generated terrain: no claims about unloaded
procedural geometry, native hardware rays, temporal accumulation, or
secondary region-specific coverage. No build/test run. Next verify native
Metal/GLES/Vulkan shader ABI, ray boundary and bilinear tap rejection,
unloaded/evicted intersecting cell refusal, negative coordinates and
nonzero render origin, and full-scene parity after feature development.
