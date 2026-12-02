# TerraWeave Geometry Clipmap — stage 6c7k12c

Parent: `71315313de4683e45d54949c1621deb6debfc1f1`. Branch: `integration/terraweave-macro-20261130`.

## Implementation

Stage 6c7k12c: staged ALR2 native relief packet with exact retained R/RG bytes, shared per-source descriptors and sorted/fixed mixed BVH tails; intentionally distinct nonpublishable candidate type pending Metal/Vulkan consumers.

- `LumaGpuReliefPacket` and `LumaGpuReliefFixedTail` produce immutable staged native wire bytes. ALR2 magic (0x414c5232) is distinct from ALPH. Existing 48B node, 64B triangle, 12-word sidecar and alpha/grain offsets are preserved; no new GPU binding or geometry owner. No current uploader accepts either candidate type.
- Relief rows carry normalized post-transform chart UV and shared 16-word descriptor offset. Descriptor contains encoding, dimensions, raw word offset, physical repeat extents, total displacement bound, continuous/composite mode and canonical grain parameters. Byte packing is explicit little-endian lanes, raw R UNORM8 or signed high/low RG16, not re-encoded solver floats. The same source descriptor is shared by all corresponding triangles.
- Construction checks live Model/material/device upload receipts and every CPU tile height against the retained decoded native bytes; unrelated authored CPU sources, stale generations, malformed charts, unused sources and incomplete fixed prefixes refuse. The CPU decoder shares the exact per-texel helper. No Model/Material pointer is kept in the staged payload.
- Sorted packets preserve existing BVH source permutation. Fixed packets bind exact procedural CPU prefix triangle bytes and leave GPU-only reserved suffix opaque. Combined 8192 procedural triangle cap, 128 sources, 16 MiB shared compact alpha/height payload, decoded reference caps and existing physical-node budget. Padding is max of grain and total relief bound, not a sum.
- Authored regression cases inspect ALR2 header/offsets, byte order for both encodings, shared descriptors, mixed alpha/grain/relief ordering, fixed opaque suffix, prefix mismatch, stale/forged receipt and continued legacy packet refusal.

## Verification

Source-level review and branch publication only. Rechecked git access in the container: GitHub host resolution failed. Full build, CTest, skill catalog generate/check, native shader compilation, Metal/Vulkan execution, visual/performance acceptance NOT RUN. The staged format is NOT yet bound to the existing native upload or refit consumers. No production activation.

## Next

Implement shared bounded ALR2 native height/anchored grain traversal and backend-specific shader adapters, validate real native dispatch and packet admission, then wire exact ModelDraw/terrain relief provenance and displaced receiver parity.
