# TerraWeave Geometry Clipmap — stage 6c7i1

Branch: `integration/terraweave-macro-20261130`. Parent: `46d78f523453ad1c3ea699f7316bf09434ceee09`. Keep isolated from main.

## Implementation
- Adds LumaWeavePagedGeometryUpload: two bounded grow-only GPU triangle/node storage pairs under the existing Luma producer. Uses GiGpuSparsePatch exact byte comparisons, real per-slot upload/read fence, checked storage writes, explicit validation and preallocated CPU state. Identical active packet is a zero-write publication; a warm inactive slot needs only changed ranges. Cold/growing/dirty slots use full copies. No partial candidate can replace the active pair.
- A failed upload preserves the accepted pair and quarantines the dirty inactive pair through its submission fence; a retry fully repairs that pair. An unfenced read blocks reuse and teardown until explicit proven GPU idle. The active pair is switched only after every range is encoded and GPU is healthy. Both Metal and Vulkan direct/PBR binding paths use it. The checked scene and revision remain owned by existing Luma post/producer. No ABI change.
- Explicit expanded paged publications use this route; legacy flat geometry upload remains unchanged. Two replicas trade bounded memory (maximum 2*(65536*64+135168*48) = 21364736 bytes, plus small legacy resources) for atomicity. Warm comparisons are against the last contents of the inactive slot, not necessarily the immediately previous frame. Native timing and memory allocation evidence pending.

## Verification
Added mock checked-storage test to gi_gpu_bvh_sparse_upload: cold upload, identical zero-write, second slot warmup, in-flight refusal, failure after a real triangle range, unchanged active bytes, fenced full repair, one-record sparse update, teardown fence. Repository build/CTest, native Metal/Vulkan, catalog and performance NOT RUN.

## Remaining
Selected STRATA/indexed LOD caster collection, automatic dynamic owners, world-scale streamed residency, indirect GI/material albedo, hardware RT and analytical MACRO parity, native acceptance. Do not merge main.
