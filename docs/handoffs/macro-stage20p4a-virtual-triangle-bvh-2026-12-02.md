# MACRO Stage 20P4a — virtual triangle BVH page foundation

Parent: `59214cb564d4983ea2b5cc1b6a6dae89807cf4bc`. Branch: `feature/macro-surface-graph-20261201`.

### Stage 20P4a — complete virtual triangle certificate and GPU-ready BVH page

The opt-in `AIVERSE_MACRO_SURFACE_RAY_TRIANGLE_VIRTUAL_CAPTURE=1` extends the upload-time triangle catalog to 128 complete affine faces per primitive and 512 per model. The default certificate limit remains sixteen. The new CPU builder expands physical metric triangle halfplanes by 50 micrometres, maps them via the dual chart basis, outward rounds bounds, and builds deterministic median-split stackless nodes with escape indices. The infinite-line cross-product broad phase has no near-parallel division. Page ABI: nearest RGBA32F data, 64 columns, up to 28 rows (28672 bytes), two header texels, ten per original face, two per BVH node. Exact face identities, smooth normals and global incidence/metric metadata retained; malformed charts and unsupported conditioning fail packing.

Standalone C++20 tests (pure CPU core) ran on Linux: 512 layouts, 32768 traversal queries against exhaustive leaf-box tests, 528384 points inside expanded triangles, PASS. Engine page packing assertions authored, not run. No production GPU page upload, new shader or history authorization in this substage; existing 16-face GPU admission remains unchanged. GPU traversal needs an explicit all-face uncertainty guard, bounded complete traversal, page lifetime/fence ownership and native root oracle before use. STRATA requires exact selected sidecar index/generation provenance, not a copied source certificate. No full engine, native Metal/Vulkan, catalog or CTest claim.

## API and ownership

- `MacroSurfaceRayVirtualBvh.h`: pure expanded-face bounds and deterministic stackless BVH.
- `MacroSurfaceRayVirtualPage.h`: exact immutable page packing and ABI.
- `certifySurfaceRayTrianglePatch(...,faceLimit)` and opt-in upload catalog limits.

## Changed paths

- `engine/render/MacroSurfaceRayVirtualBvh.h`
- `engine/render/MacroSurfaceRayVirtualPage.h`
- `tests/render/macro_virtual_bvh_standalone.cpp`
- `engine/render/MacroSurfaceRayPlanarModel.h`
- `tests/render/macro_material.cpp`
- `docs/macro.md`
- `skills/visuals/aiverse-macro/SKILL.md`
- `docs/features/macro-microgeometry.json`
- `docs/devlog/systems.json`
- `docs/handoffs/macro-stage20p4a-virtual-triangle-bvh-2026-12-02.md`

## Verification

Source anchors and both JSON documents validated during authoring. Local standalone C++20 core PASS, header Git blob hash from local test `59ead4e55fd7e6ab3c81c6104749eeba93e0d246`. Reproduce: `c++ -std=c++20 -O2 -Wall -Wextra -Werror -Iengine/render tests/render/macro_virtual_bvh_standalone.cpp -o /tmp/macro-virtual-bvh-test && /tmp/macro-virtual-bvh-test`. The isolated harness does not exercise engine packing or native shaders. Full engine, CTest, Metal/Vulkan and catalog NOT RUN. No main merge.

## Next

GPU page cache and guarded traversal, native root oracle, then STRATA exact selected-index certificate bridge.
