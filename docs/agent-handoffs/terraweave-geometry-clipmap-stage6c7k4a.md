# TerraWeave Geometry Clipmap — stage 6c7k4a

Branch: `integration/terraweave-macro-20261130`. Parent: `cf65c599c29f38ec649be5b8e0ce8ed444642ba2`. Keep isolated from main.

## Implementation
- Added explicit checked Metal complete caster-frontier dispatch to existing GpuClusterCulling. Forces no frustum cull or temporal hysteresis, one enabled primitive and bounded 2048 output ranges. Uses checked input/counter uploads. Consumes the same-frame slot before writes to quarantine partial failure. Dedicated prefix scratch belongs to existing selection slots; current owner/device/fence and buffer handles are verified.
- GpuMetadataScene records the exact staged asset identity for this route. Explicit source adapter accepts only fully staged certified rigid single-node sources and exact live pooled index/vertex storage, validates material/primitive/offset identity and source/scene/fence revisions. Host supplies actual already rebased node-world transform and one disjoint caster primitive.
- Added GPU-only scan/parallel triangle expansion: reject bad counters, range identity/extent and budget; compute exclusive triangle prefix offsets without changing selected raster records. Read actual absolute pooled index bytes and model-relative vertex index plus baseVertex; validate primitive vertex bounds and finite positions. Initialize reserved tail to degenerate triangles; shared error word refuses invalid packet. Destination is caller-owned inactive candidate, never active geometry.
- This is a standalone candidate stage, not integrated into live checked Luma. No complete bit is set until future combined refit. Caller must initialize status once and quarantine partial writes. No source geometry readback, second mesh or ECS owner.

## Remaining
Wire STRATA ranges into the existing Luma GPU caster publication and refit with a common bounded scene budget; account for reserved degenerate tail and BVH quality. Host must supply full caster roster and presentation identity; the dedicated no-frustum frontier is not asserted identical to the main-only raster LOD. Native GPU parity, streamed GPU residency, Vulkan, GPU skin, indirect GI and analytical MACRO remain open. No main merge.

## Tests
Extended existing strata_gpu_culling recording RHI fixture for no-frustum/no-history, checked transfer refusal, same-frame quarantine, stale/forged receipt, Vulkan/cap refusal, scratch lifetime and shader guards. No GPU execution is simulated by the fixture. Repository build, CTest, catalog, native Metal/Vulkan and performance NOT RUN.

Executed 32/32 structural source checks on fetched candidate and final edits: checked slot reservation/fence wrap, staged metadata identity, range validation, actual pooled buffer addressing, zero padding, status and fixture registration. This is source-level validation only; the recording fixture was authored but not compiled or executed. Repository CTest, native Metal/Vulkan and catalog NOT RUN.
