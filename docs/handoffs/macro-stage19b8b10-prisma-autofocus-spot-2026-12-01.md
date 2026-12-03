# MACRO Stage 19B8b10 — PRISMA autofocus spot

Parent: `928e872f65f67f05753837c7e3b8f66a0904c399`; branch `feature/macro-microgeometry-20261130`.

## Delivered
Stage 19B8b10: foreground-biased nine-probe MACRO autofocus spot in the existing 1x1 GPU meter. Default autofocusSpotPixels=3 native pixels, integer 0..8, zero is centre-only; bounded to distinct pixels on tiny targets. Keep valid nearer centre; otherwise choose second-nearest valid D32 sample, rejecting a lone nearer off-centre hit and sky/invalid samples. If no eligible sample, use the existing camera target. Same jitter UV as native meter. At most eight extra depth fetches total per metered view per frame, no additional pass, texture, history bytes or runtime readback. Spot-spacing changes cold seed; far-only gather protects the selected current and filtered planes; when the centre is farther than a supported near edge it can intentionally blur. Stateless/unsupported meter remains centre-only. CPU spot oracle and actual near-edge versus far-centre native readback, raw HDR/D32 parity, and radius-change reset fixtures authored with strict evidence. Source anchor and manifest structure checked; native compilation, shader compiler, physical GPU and catalog NOT RUN.

## Architecture and API
- `MacroFocus.h`: sanitized spot radius and bounded CPU order-statistic oracle; all nine probes are indexed row-major, centre index 4. Monotonic native D32 order (normal depth, existing projection contract), not average depth across an edge.
- `PrismaMacroFocusShaders.h`: meter retains centre depth if nearer; otherwise second-smallest valid D32. A single nearer off-centre probe cannot steal focus. Not a surface-ID/cluster classifier: two unrelated nearer surfaces can still vote. Sky and nonfinite/invalid samples are ignored; all-invalid or lone off-centre sample with sky centre uses camera target. Far gather unchanged except explanatory comments.
- `Prisma`: uses previously unused source.w uniform, actual integer spot spacing, cold seeds on spacing change, publishes encoded spacing. Existing per-camera texture lifetime and stateless fallback preserved. No new resource or per-pixel gather cost.

## Verification
Authored CPU checks for outlier, two-probe support, sky, centre priority, tiny targets and invalid authoring. Native material fixture uses a real shifted MACRO quad and far checker, verifies measured 1x1 state, unchanged raw HDR/D32, actual depth support and reset when setting spot to zero. Strict evidence parser requires actual native spot PASS. Structural source/manifest checks only; full native build, shader compilation, physical Metal/Vulkan, visual review and skill catalog NOT RUN. No performance measurement or main merge.

## Next
Run focused CPU/material/ICB acceptance on Mac, Vulkan where supported, evidence reader and catalog. Review actual demo motion. Non-native upscaled/transparent depth and GPU LOD/cut identity remain open.

## Changed paths
- `engine/render/MacroFocus.h`
- `engine/render/PrismaMacroFocusShaders.h`
- `engine/render/Prisma.h`
- `engine/render/Prisma.cpp`
- `tests/render/macro_material.cpp`
- `tests/render/macro_renderer_materials_metal.cpp`
- `tools/macro/verify_ctest.py`
- `tools/macro/test_verify_ctest.py`
- `docs/macro.md`
- `docs/prisma.md`
- `skills/visuals/aiverse-macro/SKILL.md`
- `skills/visuals/aiverse-prisma/SKILL.md`
- `docs/features/macro-microgeometry.json`
- `docs/handoffs/macro-stage19b8b10-prisma-autofocus-spot-2026-12-01.md`
