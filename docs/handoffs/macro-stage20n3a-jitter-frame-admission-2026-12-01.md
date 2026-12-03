# MACRO Stage 20N3a — native jitter frame admission

Parent: `e74fad5856b2746fa29f323ebcb3b7ad8c97a3d9`. Branch: `feature/macro-surface-graph-20261201`. Builds on concurrently published Stage 20N3 without replacing it.

### Stage 20N3a — complete native jitter frame admission and integer addressing

The Stage 20N3 implementation is retained. The canonical PRISMA owner now requires a coherent current **and previous** graph source table, matching each retained immutable graph proof to the actual projection, phase and native dimensions. Admission is limited to the full native replay (never the ordinary compact MRT path). The shader independently requires a bounded nonzero prior phase for route 4, vetoes route 3 under jitter, and checks the stable/native pixel indices match before the native sample is selected. Integer colour reads use an integer Y-flip of the raster index, not UV division after flipping. No history tolerance relaxation, ABI growth, extra pass or allocation. The existing diagnostic continues to count mapped CPU candidates only.

CPU assertions cover mismatched whole-frame proofs, mixed phases, projection/extent mismatch and sub-half-pixel index preservation. Shader-source assertions cover both phase gates and exact integer addressing. Native compile, shader compiler, CTest, GPU, Studio and catalog NOT RUN. The existing Stage 20N3 native acceptance fixture remains the GPU gate; its tiny-jitter positive assertion is not measured evidence of general jitter convergence.

## Changed paths

- `engine/render/MacroTemporalReceivers.h`
- `engine/render/Prisma.cpp`
- `engine/render/PrismaMacroReceiverShaders.h`
- `tests/render/macro_material.cpp`
- `tests/render/macro_scene.cpp`
- `docs/macro.md`
- `skills/visuals/aiverse-macro/SKILL.md`
- `docs/features/macro-microgeometry.json`
- `docs/devlog/systems.json`
- `docs/handoffs/macro-stage20n3a-jitter-frame-admission-2026-12-01.md`

## Verification

Source anchors and JSON structure checked. CPU, shader and native fixture assertions not executed. Required focused tests: macro_scene, macro_material, macro_renderer_materials_metal, macro_renderer_materials_pooled_metal, macro_renderer_materials_vulkan, macro_renderer_icb_metal, skill_catalog and skill_audit. Require real nonzero `PASS native graph jitter history` evidence. No main merge.

## Next

Stage 20O: true previous graph intersection/material-point proof for broader motion and jitter. Thin/masked/transmitting surfaces and LumaWeave remain open.
