# MACRO Stage 20O — paired analytical graph reintersection

Parent: `6cdf74d3f27b3ee09fffb5f0341c4ab9220a7615`. Branch: `feature/macro-surface-graph-20261201`.

### Stage 20O — bounded paired analytical graph reintersection

The first reintersection primitive accepts two explicit positive rays on one calibrated planar material chart, each with its own unwrapped base UV, physical footprint, maximum ray distance and normalized chart direction. Both rays independently run the existing scalar graph interval solver (at most 128 interval visits each). Only fully resolved, unfiltered graph fields are accepted: effective footprint <= minimum morphology scale, presentation weight exactly one, cosine >= 0.8. The same immutable program is used for both queries. Both results must be genuine bracketed positive hits, not near-contact, miss or indeterminate. Their root residual/interval diagnostics remain available.

Compare the reconstructed chart hit positions in metres without periodic wrapping, including both root interval widths and an intermediate-coordinate rounding reserve. Require normal agreement (dot >= 0.99) and separation plus reserve <= min(50 micrometres, minFeature/64). Reject periodic aliases, clipped/invalid rays, unresolved fields and inadequate numerical precision. This is a conservative near-material-point comparison, not a proof of exact mathematical equality or previous-frame visibility.

`SurfaceRayPairQuery` (64 B), `SurfaceRayPairResult` (80 B), `reintersectSurfaceRayPair` and `compileSurfaceRayPairCompute` expose a bounded CPU and generated GLSL/MSL compute adapter, at most 128 pairs per dispatch. No runtime mesh, texture, history allocation or PRISMA path added. The caller must still supply certified same-chart/primitive identity and actual previous raster ray, and validate prior native hit/depth and visibility before any history can be consumed. Stage 20N history paths remain unchanged.

CPU tests and the existing physical Texture Graph Metal/Vulkan RHI fixture exercise independently directed constant-field and real procedural grain rays, periodic alias, clipped roots, invalid/filtered input and precision rejection. The GPU fixture runs the actual paired compute program and requires bracketed roots and nonzero matches. Native build, GPU dispatch, CTest, Studio and catalog NOT RUN.

## API and ownership

- CPU-only shared planar-chart query/result; no borrowed Model pointer or history owner.
- Existing immutable scalar graph specialization and interval solver reused by the new two-ray GLSL/MSL compute function.
- Diagnostic statuses: invalid, unresolved, current/previous uncertified, different point, match. A match does not grant history without external chart/raster/visibility certificates.

## Changed paths

- `engine/render/MacroSurfaceRayReintersection.h`
- `engine/render/MacroSurfaceRayGpu.h`
- `tests/render/MacroSurfaceRayPairFixture.h`
- `tests/render/texture_graph_gpu_acceptance.h`
- `tests/render/macro_material.cpp`
- `docs/macro.md`
- `skills/visuals/aiverse-macro/SKILL.md`
- `docs/features/macro-microgeometry.json`
- `docs/devlog/systems.json`
- `docs/handoffs/macro-stage20o-paired-graph-reintersection-2026-12-01.md`

## Verification

Source anchors and JSON structure checked. Authored CPU/native assertions not executed. Run macro_material, macro_scene, texture_graph_metal_gpu, texture_graph_metal_offscreen, texture_graph_vulkan_gpu, texture_graph_vulkan_offscreen, existing MACRO native renderer tests, skill_catalog and skill_audit. Require real `PASS MACRO paired graph reintersection` evidence. No main merge.

## Next

Capture certified chart coordinates and the actual previous camera ray at the selected primitive; integrate bounded reintersection into the receiver path only with independent prior visibility/native D32 verification and measured GPU budget. Thin/masked/transmitting surfaces and LumaWeave remain open.
