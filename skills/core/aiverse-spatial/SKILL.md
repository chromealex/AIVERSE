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
