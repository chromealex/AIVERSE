# TerraWeave Geometry Clipmap — stage 6c7k12f

Parent: `bf804c1276ca8756271fee6dbf48f39582775c6f`. Branch: `integration/terraweave-macro-20261130`.

## Implementation

Stage 6c7k12f: status-gated mixed ALR2 fixed GPU refit publication on Metal/Vulkan, exact full CPU prefix and device/frame/fence/scene/revision admission; GPU-only suffix remains opaque; automatic ModelDraw/terrain relief provenance pending.

- Fixed ALR2 tails may still be inspected without a scene stamp, but the encoder requires a matching nonzero device/frame/fence/scene/revision and exact full CPU prefix bytes (including nonprocedural triangles). The builder retains at most 65536 CPU triangles; no new GPU mesh or geometry owner. Each relief source is revalidated against live Model upload receipts when the owner rebuilds the tail synchronously.
- Extend the existing mixed refit encoder with a mutually exclusive typed ALPH or ALR2 sidecar. Validate magic, counts, prefix, stamp and physical-node budget before the first write. Tail bytes follow the logical nodes on Metal, or the logical nodes plus the existing Vulkan status service node. Preserve the same ordered override/cluster/deformed expansion, single topology and bottom-up refit, final root completion bit and Vulkan status mirror. No GPU-generated vertex is implicitly given a CPU relief chart.
- `setGpuReliefCasterGeometry` and `publishFreshCheckedGpuReliefCasterGeometry` are explicit host APIs. Share the existing paged inactive-slot transaction, geometry/alpha stamps, completion and history guards; compile a separate ALR2 status PBR permutation on each backend. Status must equal exactly the accepted word before any header/ray access. Existing ordinary, ALPH and sorted ALR2 publication semantics remain.
- Recording tests author same-frame mixed publication, stamp and exact prefix refusal, both physical offsets, pipeline/partial-tail-write failure quarantine, and ordinary recovery. Extend the real Vulkan pose fixture to pack retained uploaded ALR2, execute the actual refit plus shared ray query, compare untouched tail bytes and verify invalid GPU joint status suppresses the ray. Existing native Metal/Vulkan MACRO fixtures also compile the status PBR variant.

## Verification

Source-level review and branch publication only. Local clone unavailable in this environment (GitHub DNS failure). C++ build, CTest, catalog generation/check, Metal/Vulkan shader compile/dispatch, visual/performance acceptance NOT RUN. Native Vulkan dynamic-refit fixture is authored, not executed; native Metal dynamic-refit ray execution still needs acceptance. Existing explicit host complete-roster contract remains; no automatic ModelDraw/terrain relief admission or production activation.

## Next

Wire the exact retained ModelDraw relief capture into mixed caster roster and checked publication, then terrain material palette/combined relief provenance and displaced receiver parity. Complete native Metal/Vulkan and consolidated acceptance before enabling production.
