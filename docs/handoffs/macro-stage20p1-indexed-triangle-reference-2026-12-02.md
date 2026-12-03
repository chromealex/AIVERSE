# MACRO Stage 20P1 — indexed nonplanar triangle reference

Parent: `2580233044a9eca8142a72a6851264230fd8c99d`. Branch: `feature/macro-surface-graph-20261201`.

### Stage 20P1 — bounded indexed triangle-patch reference on nonplanar geometry

Opt-in `AIVERSE_MACRO_SURFACE_RAY_TRIANGLE_REPLAY=1` together with the existing upload certificate flag captures a complete indexed primitive of up to 16 affine, physically calibrated triangles (128 faces total per model, existing 256 primitive visits). Planar certificates remain first priority. Each face retains its own original unwrapped UVs, local metric frame, vertex normals and exact index subrange. The immutable patch is aliased from the existing upload catalog only for the actual selected VB/IB, range, geometry generation and material program metric. No partial patch on overflow, degeneracy, nonorthogonal charts or unsupported deformation/UV transforms. Existing catalog invalidation handles geometry revisions.

The new CPU reference reconstructs the actual mesh-space raster ray, requires a unique face at all nine native sample centres, rejects expanded edge uncertainty, overlapping/parallel competitors and cross-face reuse, and checks interpolated smooth normals against the existing native .995 normal-alignment gate. It then uses the existing bounded per-face analytical root search in both frames, independently projects each hit and checks actual native D32 within two ULPs and native raster coordinates. This is a conservative reference for piecewise-planar tessellated surfaces, not continuous curved-surface intersection, arbitrary UV stretch, skinning, or a full-mesh acceleration structure. No new GPU ABI, buffer, pass or change to production paired history. Existing point/grid history policies are unchanged; no new triangle colour reuse is authorized.

CPU assertions author a folded two-face metric quad with shared smoothed normals and verify independent synthetic roots on both faces, seams, ambiguous geometry, stale patch and wrong owner/depth. Shared native Metal/Vulkan fixture uploads the folded quad, consumes actual direct graph D32/packed owner samples, and requires positive reference matches on both faces with production point/paired history disabled. Full compile, native shader/device tests, CTest, catalog and GPU timing NOT RUN. Production triangle selection/resolve and broader mesh coverage remain next.

## API and ownership

- `SurfaceRayTriangleFacet`, `SurfaceRayTrianglePatch`, `certifySurfaceRayTrianglePatch`, `selectedSurfaceRayTrianglePatch`: bounded immutable uploaded geometry evidence.
- `SurfaceRayHistoryProof::trianglePatch` aliases the existing model catalog. `planarProgram` remains the exact shared program alias for either reference.
- `MacroSurfaceRayTriangleReplay.h`: unique face/normal lookup, per-face raster query, previous candidate, independent native-root reference verifier.

## Changed paths

- `engine/render/MacroSurfaceRayTriangleReplay.h`
- `engine/render/MacroSurfaceRayPlanarModel.h`
- `engine/render/MacroSurfaceRayHistory.h`
- `engine/render/MacroSurfaceRayPlanarReplay.h`
- `engine/render/Renderer3DModels.cpp`
- `tests/render/MacroRendererTestScene.h`
- `tests/render/macro_material.cpp`
- `tests/render/macro_renderer_materials_metal.cpp`
- `docs/macro.md`
- `skills/visuals/aiverse-macro/SKILL.md`
- `docs/features/macro-microgeometry.json`
- `docs/devlog/systems.json`
- `docs/handoffs/macro-stage20p1-indexed-triangle-reference-2026-12-02.md`

## Verification

Source anchors and JSON documents parsed during authoring. CPU/native assertions authored, not executed. Run macro_material, macro_scene, macro_renderer_materials_metal, macro_renderer_materials_pooled_metal, macro_renderer_materials_vulkan, texture_graph_metal_gpu, texture_graph_vulkan_gpu, skill_catalog and skill_audit. Require nonzero `PASS folded triangle graph reference` for both faces. No main merge.

Stage 20P1a: propagate incidence-conditioned ray/face reconstruction uncertainty into graph footprint and paired metric reserve; reject a displaced graph UV outside its own indexed face or within the edge uncertainty margin even if projected root depth matches. Added CPU negative root-edge assertion; not executed.

## Next

Native verification, bounded GPU triangle selection and production paired resolve, broader tessellated chart and UV metric policy. Thin/masked/transmitting surfaces and LumaWeave remain open.
