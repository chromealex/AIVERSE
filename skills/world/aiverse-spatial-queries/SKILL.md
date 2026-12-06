---
name: aiverse-spatial-queries
description: Use AIVERSE C++ spatial queries (current API on the legacy modules/rts host) from any project or native module.
---

# AIVERSE spatial

Resolve paths relative to the engine root. Read `libraries/catalog.json`,
`docs/libraries.md` and `docs/native-modules.md` before integration.

## Select and integrate

- Layer: **simulation**. Current coverage: Existing game spatial queries.
- Read `engine/game/GameCore.h` as the current API authority. No Lua implementation is required.
- Read current game query API; batch queries. Never infer visibility from presentation. New spatial index adapter remains planned.
- Use the existing C++ engine API documented in the source above. This reference entry is not a standalone library target.
- Use `examples/native/libraries` as a compiling project-local example.
- Pin with `python3 tools/libraries/catalog.py pin spatial --project /absolute/game` for C++ foundation entries; verify with the same command using `verify` before upgrading.
- Do not copy algorithms into the game. Extend the common library if a reusable operation is missing.

## Contracts

IDs and indices are zero-based unless documented otherwise; task worker IDs are positive.
Keep definitions immutable. Store persistent gameplay values in NativeState values/arrays,
reconstruct transient structures locally and write changes back before returning from a tick.
Library containers do not register ECS pools, hash themselves or serialize automatically.
Never retain references across rollback. Validate commands before calling helpers.
No floating-point scores or platform RNG in simulation. Supply sim.rng() through an explicit adapter
with the documented integer range. Resolve ties deterministically; sort entity inputs by index.
Presentation.h is presentation only and must not drive simulation outcomes.

## Verify

Run `python3 tools/libraries/catalog.py check`, `python3 tests/libraries/run.py` and
`python3 tests/libraries/native_consumer.py` after integration changes.
For simulation integration run full engine tests and headless restore/template checks from AGENTS.md.
Coverage is deliberately bounded by the catalog; do not claim BT/GOAP, flow solvers or the entire
category is implemented when only its foundational API exists.

Runtime library: none. This recipe integrates an existing engine subsystem or runs host tools;
it does not provide a separate runtime implementation. Pin the engine revision for that owner.

## Common Spatial library
For new algorithms use `AIVERSE::lib_spatial` and `<aiverselib/algorithms/Spatial.h>`, `Bvh.h`, `SpatialTree.h`. Read `skills/core/aiverse-spatial/SKILL.md` for API and determinism constraints. Existing GameCore queries retain their current behavior until explicitly migrated. EVOLVE already uses common BVH. No build/tests yet.

## SPATIUM CPU snapshot (in progress)
Include `<aiverselib/algorithms/AdaptiveSpatial.h>` from `AIVERSE::lib_spatial`. The facade reuses existing integer AABB BVH and hash grid, plus a small sorted flat scan. Build from stable unique IDs and inclusive bounds; `query`, `queryPoint`, and CSR `queryBatch` return sorted unique IDs. `Config::backend` explicitly selects Flat, HashGrid or Bvh; Auto uses count, local-query hint and conservative cell replication bound, not benchmark-calibrated timing. Do not retain the derived index across ECS rollback without rebuilding at the publication barrier. No native engine consumer has been migrated. No GPU or incremental updates yet. CPU parity fixture: `spatium_cpu_parity` (not run at this stage). Existing gameplay, physics and renderer paths remain authoritative until owner-reviewed parity migration.

## SPATIUM sparse updates (stage 2)
`AdaptiveSpatial::update(span<Entry>)` changes existing IDs at an exclusive publication barrier. Flat updates sorted entry slots; grid updates bounds without re-bucketing unchanged cell ranges; BVH refreshes only dirty leaves and ancestors. Validation rejects unknown IDs, duplicates and invalid bounds before mutation. `UpdateStats` reports changed entries and visited BVH nodes. Structural additions/removals still require `build`; Auto retains its selected backend until rebuild. Grid allocation failure is not transactional. No runtime tests claimed yet. GPU presentation backends will share the query contract but cannot drive authoritative lockstep ECS.

## SPATIUM GPU flat query (stage 3)
Engine-side presentation API: `engine/spatial/GpuQueryTypes.h`, `engine/spatial/GpuQuery.h`, namespace `aiverse::spatial`. No dependency from engine to gameplay libraries. `GpuFlatQuery::initialize` creates Metal/Vulkan/GLES3.1 RHI compute pipelines where advertised; `dispatch` encodes counter reset then one thread per AABB, with conservative inward-plane frustum or inclusive AABB overlap. Input is a 32-byte float bounds record in caller-local coordinates. Output is a GPU-resident compact uint32 input-index list, capacity at least input count, and 16-byte counters; order is unspecified. The owner maps input indices to stable IDs. Invalid input bounds fail open and increment invalidBounds. Invalid query, aliasing, undersized storage or unsupported RHI rejects dispatch; callers must preserve a correct CPU fallback. No readback in production dispatch; caller owns buffers and must retain them through the last consumer fence. Use distinct buffers for concurrent queries and settle work before shutdown. Float path is presentation-only, not lockstep simulation authority. Native GPU parity runners registered but not executed; standalone CPU packet/oracle checked with GCC and Clang. GPU tree/grid traversal, GPU updates, temporal cache and engine-wide migrations remain pending.

## SPATIUM multi-resolution grid (stage 4)
CPU: `HierarchicalSpatial.h` reuses SpatialHash per level. Each ID occupies one size class; base cell size doubles per level, huge extents use an explicit oversized fallback. `AdaptiveSpatial::Backend::HierarchicalGrid` supports build, AABB/point/batch and sparse bounds updates including migration between levels. Auto admits it only with localQueries + preferHierarchicalGrid (default false); no measured selection policy yet. Structural insert/erase is available in the standalone grid; the facade still rebuilds on membership changes.
GPU: `engine/spatial/GpuGridTypes.h` builds an immutable CPU-cooked sparse grid packet from local float bounds; each input occurs once, with its original index. Each group has up to 64 rows and a conservative union AABB. `GpuGridQuery` dispatches a real Metal/Vulkan/GLES3.1 compute query over blocks, then tests surviving entries and atomically compacts input indices in device memory. It uses four storage buffers and shared RHI; GLES requires four advertised SSBOs. Counters reserved0=invalidPacket, reserved1=testedEntries. A flagged result is unusable; a GPU consumer must check the flag and use a conservative fallback. Packet buffers must originate from the trusted builder, be immutable until last consumer fence and match the query's entry/block counts. Range checks do not prove packet topology. Grid construction/refit is not GPU-resident yet; blocks are a flat sparse directory, not a parent/child hierarchy. No existing engine consumer switched.
Verification: isolated CPU packet probe passed GCC and Clang; native GPU acceptance and committed-tree CTest not run. No speedup claim.

## SPATIUM wide BVH (stage 5)
CPU: the existing `Bvh<N,Id,Width>` implementation now supports Width=2,4,8 with shared Entry type, stable IDs, balanced partitions, exact AABB/point results, full and sparse refit. `AdaptiveSpatial::Backend::Bvh4` and `Bvh8` participate in build/query/batch/update. Auto defaults to binary and can opt into wider BVH via preferredBvhWidth=4/8; no automatic measured winner yet. Wide nodes are scalar and uncompressed; SIMD/SoA/quantized layout and rebuild-quality policy remain future work.
GPU: `engine/spatial/GpuWideBvhTypes.h` builds an immutable forest of wide trees from the sparse-grid packet. Each independent root covers up to 64 leaf blocks; nodes have uncompressed float bounds, monotonic escape links and a root directory in the same buffer. `GpuWideBvhQuery` dispatches bounded stackless traversal (<=127 node visits per root) with Metal/Vulkan/GLES3.1 compute and GPU-resident original-index compaction. Reuses conservative grid/flat predicates, four storage buffers and existing counter ABI (reserved0=invalidPacket, reserved1=testedEntries). Trusted builder packet and fence leases are mandatory; a flagged output must be discarded in favor of a conservative fallback. Range checks are not a full topology certificate. Build is CPU-side; GPU refit/build and quantization remain pending.
Isolated byte-matched source probes passed GCC and Clang: integer BVH2/4/8 parity and sparse refit in 2D/3D (4097 entries, 150 queries per dimension), GPU packet CPU traversal parity (2182 entries, 66 queries for each width). Native shader execution, full CTest and engine migration not verified. Node counts are not timings.

## SPATIUM quantized wide BVH (stage 6)
Engine-side float presentation API: `engine/spatial/GpuQuantizedBvhTypes.h`, `SpatialSimd.h`, and `GpuWideBvhQuery.h`. `buildGpuQuantizedBvh` cooks the same trusted wide forest with root-local 16-bit low/high codes, exact float root frames, outward guard bins and conservative decode padding. Each node/root record is 32 bytes instead of 48; leaf entry buffer remains uncompressed. Invalid or uncertifiable bounds bypass coarse rejection. `queryQuantizedBvhCpu` provides sorted exact leaf results for the same packet, with SSE2/NEON/scalar float AABB tests and scalar frustum testing. This is not a quantized integer ECS tree or multi-node SoA SIMD path. `GpuQuantizedBvhQuery` shares the existing stackless shader traversal and RHI lifecycle; callers must retain trusted immutable packet buffers and handle invalidPacket with a conservative fallback. GPU cooking/refit, native shader/device acceptance, automatic CPU/GPU selection, and engine-wide migration are pending.
Exact checked-in standalone CPU fixture compiled and passed on GCC and Clang x86 SSE2 (source blob hashes matched). Both widths, 2182-object scene, degenerate/extreme inputs, empty packets, 130 AABB/frustum queries per case and width. Node-buffer bytes decrease by one third; whole-index savings and GPU latency are not established. ARM NEON path authored but not executed.

## SPATIUM GPU Morton build/refit (stage 7)
Engine presentation API: `engine/spatial/GpuMortonBvhTypes.h`, `GpuMortonBvhBuild.h`. `planMortonBvh(count)` provides bounded scratch/output bytes, counts and logical work estimates. `GpuMortonBvhBuilder` generates 30-bit Morton keys (10 bits per axis), parallel merge-rank sorts unique (key, input ordinal) pairs without power-of-two padding, scatters exact input AABBs, builds leaf bounds and assembles bounded BVH8 forests entirely on GPU. Each leaf holds <=8 objects and each root <=64 leaves/73 nodes. Result uses existing uncompressed wide traversal ABI; call `GpuWideBvhQuery` with tree={plan.nodes,plan.roots,8,0}. Domain affects ordering quality, not exact leaf queries. Full build uses a key pass, merge rounds, and three materialization passes; topology-stable refit reuses the saved key permutation and runs only the last three passes. This is a Morton-ordered balanced forest, not radix-tree/Karras LBVH, SAH, radix sort, dirty-only GPU refit or GPU quantized encoding.
Caller owns all six buffers and must keep them nonaliasing, storage-bindable and fence-pinned; retained permutation must not be overwritten/released and topologyRevision must certify stable source ordinal identity. Failed or partially encoded build/refit must not be published; use a safe fallback. Empty build is rejected by GPU builder (CPU oracle accepts it); handle empty queries with existing reset. Limit 4,000,000 entries, budget estimates are not timings. LUMA's existing triangle-specific Morton code has not been migrated; shared sort-kernel consolidation is part of future owner-reviewed migration. No engine callers switched.
Exact standalone CPU fixture passed GCC/Clang and ASan/UBSan (43 cases, 1462 queries). Isolated direct GLES 3.2 Mesa llvmpipe GLSL execution compiled/linked five build passes plus existing wide query/reset; 24 builds/refits, 48 direct GPU AABB/frustum queries and 408 CPU AABB queries on readback matched. This is a software backend bypassing AIVERSE RHI, not hardware GPU or native RHI acceptance. Metal/Vulkan/GLES full RHI tests and timing remain pending.

## SPATIUM selective GPU refit and native compression (stage 8)
`engine/spatial/GpuMortonMaintenanceTypes.h`, `GpuMortonMaintenance.h`: after a trusted Morton build, `GpuMortonMaintenance::prepare` generates a GPU inverse ordinal permutation and a borrowed binding to the existing node/entry buffers. The caller must supply the complete list of changed source ordinals, stable topology revision, nonaliasing storage buffers, and exclusive fence-safe mutation leases; invalidate the binding when the underlying build/permutation is replaced. `refit` clears flags, atomically marks dirty leaves (duplicates safe), refreshes only marked leaf AABBs and exact entries, then recomputes affected parents/roots. A malformed dirty ordinal or inconsistent inverse forces a complete leaf refresh in the same GPU sequence. It still scans flags over all leaves/roots and budgets the worst case; not sparse indirect scheduling. Empty dirty list is an explicit no-op. Stage 7 leaf scratch is not maintained by the selective path; a later full refit regenerates it.
`compress` encodes the whole trusted Morton forest in GPU memory to existing 32-byte root-local quantized records, with guard bins and conservative decode/containment checks. Original entries are shared with `GpuQuantizedBvhQuery`; uncertifiable bounds bypass coarse rejection. Recompress after changing the plain tree before using the compact view. No readback required; plain tree and compact output coexist during maintenance, so node-format savings do not imply reduced peak VRAM. Compression is full-forest for now. Failed partial encode invalidates the mutated snapshot; do not query or publish stale data. Caller must preserve a correct fallback.
Standalone exact CPU fixture passed GCC/Clang and ASan/UBSan (12 sizes, 408 queries). Isolated direct GLES 3.2 Mesa llvmpipe execution of six maintenance shaders and existing wide/compact traversal passed 47 build/update scenarios, 188 direct device AABB/frustum queries and 799 CPU queries on readback. This is software GLSL execution outside AIVERSE RHI, not hardware GPU or native Metal/Vulkan acceptance. Full CTest and engine-wide migration pending.
