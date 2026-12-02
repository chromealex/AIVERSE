# TerraWeave Geometry Clipmap — stage 6c7k8d3

Parent: `9aa8d360ba03a9d12d37b5088c688092e8fd6985`. Branch: `integration/terraweave-macro-20261130`.


### Stage 6c7k8d3 — checked retained ModelDraw alpha capture

Actual successful uncompressed RGBA8 uploads can retain immutable one-channel alpha levels: nearest base level and explicitly uploaded alpha-coverage mip chains only. The existing keepPickingGeometry mask path opts in before upload; shared cache borrow/promotion copies the actual handle-bound generation, and release drops the model lease. Failed explicit mip uploads, driver-generated mips, compressed/VT/procedural sources and uncertified pre-resident textures do not acquire a receipt. The explicit CPU-only `LumaCpuAlphaDrawCapture` reuses the actual retained ModelDraw selection/pose/wind/UV path, existing renderer tap and shared inspection/triangle limits. Image generations are shared without copying alpha bytes per instance; original triangles and transformed UV/cutoff sidecars are sealed into the immutable reference after host completeness/lifetime proof, frame/fence, model revision and texture checks. The public legacy/native adapter cannot opt in and still refuses filtered coverage. Different colour/shadow vertex-alpha coverage, draw fade, unsupported geometry or native sampler policy remain unadmitted. No native sidecar binding, raster LOD parity, scene-wide mixed-owner integration or production activation yet. Recording regressions authored for actual Model upload, fallback refusal, transformed material overrides, stale revision, frame and budget refusal, and immutable lifetime. Build, CTest, catalog and native GPU NOT RUN.

## Files
- engine/render/Model.h
- engine/render/Model.cpp
- engine/render/GiCpuAlphaVisibility.h
- engine/render/LumaRigidModelCasterSource.h
- engine/render/LumaModelDrawCasterSource.h
- tests/render/rt_deform_visibility_caster.cpp
- docs/features/terraweave-geometry-clipmap.json
- docs/terrain/geometry-clipmap.md
- docs/luma-native-lighting.md
- skills/world/aiverse-terraweave/SKILL.md
- docs/terrain/AGENT_HANDOFF.md
- engine/render/GiCpuAlphaImage.h
- engine/render/ModelCheckedAlphaDrawSidecars.h
- engine/render/LumaCpuAlphaDrawCapture.h

## Verification
Authored recording test using uploadStandaloneImage and explicit mip writes, plus exact retained capture/override/expiry/refusal/lifetime checks. No native build, CTest, skill catalog check or GPU execution in this authoring environment. No claim of production readiness.

## Next
Introduce a separate checked native sidecar packet with source correspondence preserved through CPU build and GPU refit, explicit per-hit mip footprint, bounded atlas/SSBO bindings, status-gated Metal/Vulkan traversal and native parity. Then integrate the complete mixed scene owners, actual Horizon/impostors, Caverns and analytical MACRO.

## Follow-up hardening
On source review of commit `98b0e8b23cc819a7fa536bb002cbdbe1e9162c6e`, replaced per-draw exact-capacity reserves with bounded geometric growth and charged the copied alpha receipt/image tables to the same inspection budget, including opaque draws. No native build/CTest/catalog executed.
