# MACRO Stage 20P5a — exact STRATA selected cluster provenance

Parent: `62d4858e57db52a43e442d274ccb3e431e52e366`. Branch: `feature/macro-surface-graph-20261201`.

### Stage 20P5a — exact STRATA cluster provenance and residency publication

Opt-in `AIVERSE_MACRO_SURFACE_RAY_STRATA_REPLAY=1` together with the existing upload certificate flag captures original oriented vertex triples and metric facets before the CPU mesh is released. The additional bounded source inventory supports up to 2048 complete affine faces per primitive and 4096 per model, including primitives that exceed one 128-face virtual page. It is not directly a replay patch. At PortableSource staging, match each complete candidate cluster's actual asset index triples to unique source faces (cyclic rotations allowed; reversed winding, unknown/generated triangles, degenerate and ambiguous/duplicate faces rejected). Preserve original charts/normals, label the certificate by logical cluster index range. Up to 1024 primitive/node visits, 4096 certified faces per staged source and 128 faces per selected node. No approximation by cluster bounds, counts or hashes. Optional proof failure leaves ordinary STRATA rendering unchanged.

Publish only the selected unmerged, noncompacted CPU frontier after its actual GPU span is selected, using a private alias catalog with the exact source proof/revisions, VB/IB, base and selected range. At most 128 published records per alias. Streaming uses the in-memory immutable index asset; revoke all previous alias residency epochs before every update (including unchanged/failed updates), with fresh preparation required for a live certificate. Old CPU patches remain immutable but cannot authorize a stale current draw. The exact current source generation and device are rechecked on inspection. Disk-backed indices, GPU indirect cuts, merged/compacted alias cuts and arbitrary simplified triangles are intentionally not authorized. No new GPU allocations or writes; stage diagnostics report CPU certificates/faces, not actual raster coverage.

This substage exposes the exact selected-node proof for the next paired-history consumer. Renderer3D/PRISMA history admission remains unchanged, including current-only portable/GPU receiver policy. GeometryScene alias reuse, stable entity identity, multi-cluster temporal scheduling and exact disk-upload evidence remain open. Standalone C++20 index lookup test PASS (6144 cases, 132096 matched faces plus explicit duplicate/overflow/degenerate checks). Full engine and native GPU, catalog and CTest NOT RUN.

## API and ownership

- `MacroSurfaceRayClusterIndices.h`: exact oriented index lookup and bounded source/cluster policy.
- `MacroSurfaceRayStrataProof.h`: immutable cluster patches and private per-alias selected-draw proof.
- `Model::macroSurfaceRayStrataAliasCatalog`: CPU-only selected proof, invalidated on geometry changes.
- `PortableSource`: staged immutable node map and weak residency-epoch token, invalidated before updates and shutdown.
- `selectedSurfaceRayStrataPatch`: exact actual span inspection; not permission to consume temporal history.

## Verification

Linux standalone executed: `c++ -std=c++20 -O2 -Wall -Wextra -Werror -Iengine/render tests/render/macro_strata_cluster_standalone.cpp -o /tmp/macro-strata-test && /tmp/macro-strata-test` -> `PASS cases=6144 matchedFaces=132096`. Exact tested Git blobs `9a43280300706aeaa636ae23d96c08eb7b0bc554` and `135c57d2ff40b8ca41768572a828befaeb51f819`. CPU source matcher only; native fixture authored but NOT RUN. Engine build, CTest, Metal/Vulkan, catalog, actual GPU residency/fence execution NOT RUN. No main merge.

## Next

Bind proof to Renderer3D selected command and stable per-instance identity without enabling ordinary/static cache paths; require strict paired plan, avoid stale cached aliases; then multi-cluster GPU scheduling and disk/compacted/GPU-selected exact provenance.

## Changed paths

- `engine/render/Model.h`
- `engine/render/MacroSurfaceRayPlanarModel.h`
- `engine/render/StrataPortableRender.h`
- `engine/render/StrataPortableRender.cpp`
- `docs/macro.md`
- `skills/visuals/aiverse-macro/SKILL.md`
- `docs/features/macro-microgeometry.json`
- `docs/devlog/systems.json`
- `tests/render/macro_renderer_materials_metal.cpp`
- `engine/render/MacroSurfaceRayClusterIndices.h`
- `engine/render/MacroSurfaceRayStrataProof.h`
- `tests/render/macro_strata_cluster_standalone.cpp`
- `docs/handoffs/macro-stage20p5a-strata-cluster-provenance-2026-12-02.md`
