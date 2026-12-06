---
name: aiverse-spatial
description: Reuse generic integer spatial grids, hashes, BVH, quadtrees and octrees in native C++.
---
# Spatial
Link AIVERSE::lib_spatial or AIVERSE::libraries. Include <aiverselib/algorithms/Spatial.h>, Bvh.h or SpatialTree.h. Namespace aiverse::lib::algorithms.
- SpatialGrid2D/3D: ordered cells; SpatialHash2D/3D: hashed cells; both support upsert, erase, query, queryBatch.
- Bvh2D/3D: build from Entry{id,bounds}, refit same IDs, queryPoint/query. Prefer for static large overlapping extents.
- Quadtree/Octree: fixed root, dynamic upsert/erase, node recycling.
- Bounds inclusive integer; convert half-open max to max-1 only for nonempty extents.
- AABB results sorted by ID. Radius/nearest/segment use long double, not cross-platform lockstep guaranteed. Nearest exhaustive.
- Concurrent const reads only with separate output buffers and no writers. Batch CSR offsets.
- EVOLVE uses Bvh2D through EvolveSpatialIndex.h; rebuild at tick barrier.
- No compilation or tests yet. Do not duplicate these algorithms.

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
