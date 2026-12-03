# MACRO Stage 20O1 — uploaded planar chart provenance

Parent: `e267b56018a641951879990b83203337df0fb7ab`. Branch: `feature/macro-surface-graph-20261201`.

### Stage 20O1 — uploaded planar chart provenance and native-ray reference consumer

Experimental `AIVERSE_MACRO_SURFACE_RAY_REINTERSECTION=1` is read at the original model geometry upload and at selected receiver publication. After the actual VB/IB upload succeeds, capture a bounded model-owned immutable catalog (at most 32 charts, 256 mesh/primitive visits) of exact affine metric charts containing one triangle or two edge-sharing triangles. Retain the local basis, unwrapped UV corners, exact primitive/index range, geometry revision and uploaded buffer identity; no copy of model vertex/index arrays, GPU allocation or Model lifetime pin. Reject nonplanar, degenerate, overlapping/disjoint triangles, nonconstant normals, incompatible metric, nonidentity UV transform, deformed/skinned/morphed/portable or selected-LOD ranges that cannot be certified. Geometry revision invalidates the catalog. Only a selected opaque graph draw with matching exact upload range can attach the aliased immutable chart and program to its existing receiver proof. Turning on the flag after upload cannot fabricate a missing chart.

The CPU reference consumer reconstructs each actual native pixel ray from that frame's raster projection and rigid pose (including a certified jittered projection), intersects the physical chart plane, verifies an interior 3x3 neighbourhood of one triangle, and bounds the footprint from its adjacent native sites. It rejects poor inverse-projection precision, clipped or unsupported rays. Reproject the current actual D32 hit to select the prior native texel; independently validate the previous full-hit route and owner, same immutable program/chart and stable receiver identity. Re-run both analytic interval searches, compare unwrapped metric roots with reconstruction reserves, and verify each computed root against that frame's actual D32 within two ULPs. Prior root depth is compared to actual prior native depth, not the projected depth of the current ray. This is a conservative planar reference, not a general mesh/visibility proof or exact material-point equality.

The production renderer publishes provenance only. PRISMA temporal colour mapping still uses Stage 20N; the paired reference does not authorize or change a production colour blend. No production CPU readback, new GPU pass, per-pixel allocation or automatic graph reintersection in this stage. CPU synthetic assertions cover geometry validation, source/range identity, independent perspective projections, actual candidate selection and wrong owner/depth/route rejection. The existing native Metal/Vulkan material fixture enables capture at upload and tests a bounded set of real narrow-perspective current/prior hit samples, including prior fallback rejection. Native compile, CTest, shader compiler, physical GPU and catalog NOT RUN.

## API and ownership

- `SurfaceRayPlanarCatalog` is optional model-owned bounded CPU metadata, reset by `markGeometryChanged`; it is never a GPU or mesh owner.
- `SurfaceRayHistoryProof::planarChart` / `planarProgram` alias immutable owners; selected source proof requires original buffer and range identity.
- `surfaceRayPlanarPreviousCandidate` / `verifySurfaceRayPlanarReintersection` are synchronous reference queries against actual current/prior visible labelled native hits. No temporal history is granted by publishing a chart alone.

## Changed paths

- `engine/render/Model.h`
- `engine/render/Model.cpp`
- `engine/render/MacroSurfaceRayHistory.h`
- `engine/render/Renderer3DModels.cpp`
- `engine/render/MacroSurfaceRayPlanarModel.h`
- `engine/render/MacroSurfaceRayPlanarReplay.h`
- `tests/render/macro_material.cpp`
- `tests/render/macro_renderer_materials_metal.cpp`
- `docs/macro.md`
- `skills/visuals/aiverse-macro/SKILL.md`
- `docs/features/macro-microgeometry.json`
- `docs/devlog/systems.json`
- `docs/handoffs/macro-stage20o1-uploaded-planar-chart-provenance-2026-12-01.md`

## Verification

Source anchors and JSON structure checked. CPU/native assertions authored, not executed. Run macro_material, macro_scene, macro_renderer_materials_metal, macro_renderer_materials_pooled_metal, macro_renderer_materials_vulkan, texture_graph_metal_gpu, texture_graph_vulkan_gpu, skill_catalog and skill_audit. Require real nonzero `PASS planar graph reintersection reference` evidence. No main merge.

## Next

Implement a bounded graph-specialized GPU receiver consumer that uses the actual prior raster ray/chart certificate and independently verified prior native owner/depth. Keep ordinary, exact-grid and opt-in point history separate. Native acceptance and measured GPU budget remain mandatory. Thin/masked/transmitting surfaces and LumaWeave remain open.
