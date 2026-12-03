# MACRO Stage 19B8b7 — automatic native detail

Branch: `feature/macro-microgeometry-20261130`; parent: `0d41571a1494c9f3a6db3e64d2c81429f413ceef`.

## Delivered
Stage 19B8b7: one shared native/ordinary batch screen mask and analytical eligibility, original full-view resolution/metric projection, union over all actual members. Base/colour retreat retains opt-in native receiver MRT if a MACRO-capable material is present, and mode changes cannot match old receiver mappings. Fixed-range homogeneous Metal GPU ICB can select all physical modes including deliberate Base when mask=0; reject accidental base shader downgrade. CPU portable STRATA aliases use their actual selected primitive bounds and borrowed source proof, current-only history because index offsets may be reused across cuts; Vulkan GPU-selected STRATA and unknown LOD retain authored detail conservatively (no readback or CPU cut selection). Authored approach/retreat and physical ICB four-tier regressions, CPU mask/admission tests and strict evidence. Existing rigid fast path, quotas and unsupported-route fallback retained. Build, shader compiler, physical GPU and catalog NOT RUN.

## Architecture
- Renderer3D::macroBatchScreenDetail and macroBatchAnalyticEligible are shared by ordinary drawModelBatch and native MRT preflight. Preflight uses original sorted/ICB member order, full view projection and exact authored chart profile. Native binds the selected physical mode; no cropped-screen recalculation.
- A batch keeps the union of all members' projected detail, rather than a leader-only mask. Actual STRATA portable ranges are rendered unchanged; dynamic GPU selection and unknown ranges keep the conservative authored cap.
- Auto ICB Base is admissible only on a deliberate zero screen mask; GPU-authored instance and token lifetime are unchanged.
- Auto Base/colour native metadata keeps current receiver ownership; mode-aware matching rejects the changed source. Portable cut identity is current-only because a compact index region may change content without changing the model revision.

## Verification authored
- CPU projected mask union, ICB mode gate and existing threshold/cap coverage.
- Native direct approach/retreat over seven poses and exact physical modes; ordinary/native HDR/D32 parity, owner visibility and per-source mode change rejection.
- Physical Metal automatic ICB 4 tiers, true token submission counters and ordinary/native parity. Strict evidence parser requires both new markers.
- Source/manifest/structural checks only. Compilation, shader build, GPU acceptance and skill catalog not run.

## Targeted acceptance
Use the Stage 19B8b6b native commands with `feature/macro-microgeometry-20261130` HEAD; build macro_material, macro_scene, macro_appearance_shader_tests and macro_renderer_materials_metal, run `macro_renderer_materials(_pooled)?_metal`, `macro_renderer_icb_metal`, and Vulkan material fixture where supported. Check `python3 tools/macro/test_verify_ctest.py` and skill catalog.

## Remaining
GPU-selected frontier history identity, broad heterogeneous ICB and GPU-single native receivers remain unadmitted. GPU-selected unknown cuts do not use guessed screen scale. No main merge.

## Changed paths
- `engine/render/MacroProjectedDetail.h`
- `engine/render/Renderer3D.h`
- `engine/render/Renderer3DModels.cpp`
- `engine/render/Renderer3D.cpp`
- `tests/render/macro_material.cpp`
- `tests/render/macro_renderer_materials_metal.cpp`
- `tools/macro/verify_ctest.py`
- `tools/macro/test_verify_ctest.py`
- `docs/macro.md`
- `skills/visuals/aiverse-macro/SKILL.md`
- `docs/features/macro-microgeometry.json`
- `docs/handoffs/macro-stage19b8b7-automatic-native-detail-2026-12-01.md`
