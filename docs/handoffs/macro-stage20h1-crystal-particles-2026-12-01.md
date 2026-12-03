# MACRO Stage 20H1 — airborne analytical crystals in SpectraFX

Parent: `32324f6cc539cea608e036aa5d4ebba57bdff975`; intended branch `feature/macro-microgeometry-20261130`.

## Delivered
Opt-in hexagonal crystal and sixfold branched snowflake particles on the existing SpectraFX GPU-emitter draw path. Reused normalized 1/19-piece solid from surface MACRO. Existing GPU simulation and sorted/packed CPU twin are unchanged; no individual mesh asset, texture, state buffer or per-particle allocation. Both GLSL and MSL use the same clipping source as MACRO. Crystal-only program, existing shared quad and remapped position texture, 208-byte U0; default billboard keeps the exact previous shader and 128-byte U0. Real nearest-hit fragment depth on resolved particles, existing opaque scene depth test, no particle depth writes. Smooth screen-space LOD with cheap coarse disc at <=5px projected radius and resolved shape at >=24px (smaller projected bounding-box axis). Fixed world-space emitter orientation and midpoint variation; stable across GPU sort and CPU-twin reorder.

## API and implementation
- `MacroCrystalShaders.h` owns the shared GLSL/MSL shape clip implementation. Surface call wrapper retains the original seeded variation; no material/particle state in shared shader. CPU reference `MacroCrystal.h` remains unchanged except comment.
- `SpectraFxGpuBillboardRenderer::Appearance`: append Shape enum (Billboard=0, HexCrystal=8, Snowflake=9), crystalThicknessRatio (full thickness/radius .01..1), finite nonzero crystalNormal. Existing aggregate initializers stay valid. `validAppearance` and `prepareAppearance` admit optional pipelines at resource-safe point; direct draw requires successful admission. HybridEmitter and shared arena prepare before playback; shape and active crystal settings participate in shared-arena compatibility. Legacy path never compiles optional pipeline.
- `SpectraFxCrystalParticleShaders.h`: conservative projected oriented box, clipped NDC quad, reconstruct near/mid ray from inverse VP, bounded normalized radius interval [0,4], shared earliest-entry solid intersection. Standard backend clip range and true resolved depth, native alpha/additive blend, scene depth read via hardware test, no write. Legacy sorted/compacted index mapping remains unchanged. A direct native caller prepares the appearance then calls the existing draw API.
- Asset v1 optional fields `appearance.shape`, `crystalThicknessRatio`, `crystalNormal`; strict parser and transactional output. Example `examples/spectrafx/crystals/snowflake.gpu.json` uses 1.5mm radius, 4096 capacity, sorted alpha and CPU twin fallback. Place into project `fx/gpu/snowflake.gpu.json`.

## Verification
Source-only checks PASS: shared GLSL/MSL plane/hex/arm code and shape union identical to prior code apart from variation moved to caller, legacy GLSL/MSL billboard literal sources identical, both surface/particle kernel composition present, U0 sizes and admission/grouping anchors present, example JSON parses, native/CPU regression source anchors present. Feature manifest JSON parsed. Authored `spectrafx_contract` parser/source checks and `spectrafx_metal_rhi` real GPU image checks (CPU shape away from edges, hex/flake distinction, CPU twin, depth threshold vs ordinary plane, LOD retreat). No full build, CTest, shader compilation, physical Metal/Vulkan, Studio runtime, catalog, visual or performance acceptance executed. Existing tests not claimed green. On Mac build targets `aiverse_spectrafx_contract_tests`, `aiverse_spectrafx_metal_rhi_test` in the external build, then `ctest --test-dir <build> -R '^(spectrafx_contract|spectrafx_metal_rhi|macro_analytic|macro_appearance_shaders)$' --output-on-failure`; run broader MACRO/SpectraFX acceptance before main merge.

## Limits and next
Unlit VFX appearance, fixed common shape/orientation, no per-particle identity/rotation, exact silhouette edge AA, transparent ice optical transport, caustics, or authoritative collision. Alpha sorting remains by center; coarse/transition depth and opacity are approximations, not area-calibrated. Eye-plane-crossing proxy boxes are rejected rather than drawing a full-screen rectangle per particle; invalid inverse and extreme precision fail closed. No measured GPU budget. 20H2: stable particle identity through packed CPU twin and GPU index maps, deterministic crystal variation and per-particle tumble; add view/clip/occlusion regression, then 20I PHYSIS/TerraWeave authoritative accumulation/melt/compaction/transport and explicit presentation adapter. Studio typed crystal controls remain pending. No main merge.

## Changed paths
- `engine/render/MacroCrystalShaders.h`
- `engine/render/MacroAnalyticShaders.h`
- `engine/render/MacroCrystal.h`
- `engine/fx/SpectraFxCrystalParticleShaders.h`
- `engine/fx/SpectraFxGpuBillboardRenderer.h`
- `engine/fx/SpectraFxGpuEmitterAsset.h`
- `engine/fx/SpectraFxHybridEmitter.h`
- `engine/fx/SpectraFxGpuSharedArena.h`
- `engine/fx/SpectraFxHybridPlayback.h`
- `tests/spectrafx_contract_test.cpp`
- `tests/spectrafx_metal_rhi.mm`
- `examples/spectrafx/crystals/snowflake.gpu.json`
- `docs/macro.md`
- `docs/spectrafx-gpu-runtime.md`
- `skills/visuals/aiverse-macro/SKILL.md`
- `skills/visuals/aiverse-spectrafx/SKILL.md`
- `docs/features/macro-microgeometry.json`
- `docs/handoffs/macro-stage20h1-crystal-particles-2026-12-01.md`
