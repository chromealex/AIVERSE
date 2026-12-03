# MACRO Stage 19B8b9 — PRISMA autofocus adaptation

Parent: `3fee5f6b99c67c762454c40c05ec39388c85c893`; branch `feature/macro-microgeometry-20261130`.

## Delivered
Stage 19B8b9: per-view GPU MACRO autofocus adaptation. Optional checked 1x1 RGBA32F ping-pong stores filtered and current metric focus plus filtered tier radius cap; no runtime readback. Default responseSeconds=.15 (0 stateless, 2 max), exponential time response, 100 ms delta cap and 2 s idle reset. Current and filtered focal planes both protected; radius can ramp up but never exceed the current tier cap. Fixed focus, disabled/failed/skipped passes, explicit cuts, resize, changed depth projection and unsupported RGBA32F do not reuse old state. Fenced retirement and per-view memory accounting; no changes to canonical colour/D32 history or geometry. CPU policy and actual native 1x1 readback/transition/interleaved-view/cut/opt-out fixtures authored; strict native evidence requires actual adaptation PASS, unsupported devices retain stateless runtime fallback but cannot certify this feature. Native compilation, shader compiler, physical GPU and catalog NOT RUN.

## Architecture and API
- `MacroFocus.h`: sanitized responseSeconds, bounded elapsed-time response and reference filter. First frame seeds exactly. A new plane is protected even if the previous focus is farther away.
- `PrismaMacroFocusShaders.h`: meter samples current native depth with the same jitter UV as the far gather. Full precision history contains filtered distance, current distance, bounded radius cap, validity. Far gather uses the larger of filtered/current focus distances; failed optional meter leaves the previous stateless gather available. Radius decreases immediately on tier retreat, rises with adaptation; Base remains off.
- `Prisma`: one pair of 1x1 RGBA32F textures (32 bytes payload per admitted view plus allocation overhead). Only successful far gather commits the meter index. No new ECS or geometry data. Shared scratch depth, never attached D32. Per-view reset/retirement and memory accounting included. Explicit `responseSeconds=0` or fixed focus bypasses the meter. Existing authored DoF/tilt-shift and native-size admission remain authoritative.

## Verification
Authored CPU response/guard/cap/reset checks and native material GPU oracle for actual 1x1 state, metric plane move, view isolation, cut, disable/resume and retirement. Strict evidence parser requires actual native autofocus PASS. Source anchor and JSON structural checks performed during authoring. Full native compile, shaders, physical Metal/Vulkan, catalog and visual motion quality NOT RUN. No performance claim. No main merge.

## Next
Run focused MACRO CPU, dedicated/pooled Metal, ICB Metal, Vulkan where supported and evidence reader/catalog. Review macro lens video in real demo; non-native upscaled/transparent depth and GPU LOD/cut identity remain open.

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
- `docs/handoffs/macro-stage19b8b9-prisma-autofocus-2026-12-01.md`
