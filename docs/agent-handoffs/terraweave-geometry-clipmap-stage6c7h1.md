# TerraWeave Geometry Clipmap — stage 6c7h1

Branch: `integration/terraweave-macro-20261130`. Parent: `96717561f44842ea79101d9d7c2fd274cb400f09`. Keep isolated from main.

## Implementation
- Adds opt-in expanded aggregate capacity 65536 to the shared BVH validator, chunk BLAS cache refresh and paged arena; existing defaults/flat pack and per-BLAS limit remain 8192. Arena refuses a cache that does not contain the exact immutable chunk source.
- GiGpuPagedCasterPacket uses stable ordered 2048-triangle source pages, exact byte comparison of previous validated input, existing immutable geometry builder, cached BLAS and paged TLAS/BLAS arena. Unchanged pages preserve CPU identities/addresses; new pages are staged and verified, and committed only on accepted upload callback. No new GPU owner or shader ABI.
- Clipmap collector can produce a bounded expanded exact mask/remaining caster stream, still filters suppressed fallback casters. Existing flat builder stays capped. Optional scope.automaticLuma.paged selects the expanded route and explicitly charges the chosen live triangle budget.
- Luma screen GPU upload validates the explicit physical capacity. Fresh checked publication stages its restriction before upload and commits it only on successful replacement. Ordinary publications retain default limits. Existing Luma allocates/uploads complete buffers; paged CPU layout is not yet a sparse GPU upload implementation.
- Source order changes can invalidate subsequent fixed pages. The host must still supply complete correct casters and keep the cache on the owning presentation thread. No implicit WorldScene or production activation.

## Verification
Added a 9000-triangle distinct-surface CPU regression to gi_gpu_paged_bvh covering explicit capacity, legacy refusal, ray parity across pages, warm reuse, rejected upload, single-page edit, invalid input and removal. Repository CTest, build, native GPU, catalog and performance NOT RUN.

## Remaining
Automatic WorldScene caster extraction (CPU visual data may be released, collision proxies are not exact render LODs), remaining fallback/vegetation/building owners, GPU sparse upload and large-world streaming, nonzero undisplaced morph, indirect GI, hardware RT and analytical MACRO parity, real Metal/Vulkan acceptance. Do not merge main.
