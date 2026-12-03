# MACRO Stage 19B8b12 — PRISMA bokeh budget

Parent: `d9c289957a4f47eacd9d9c92af31602dcca15eb7`; branch `feature/macro-microgeometry-20261130`.

## Delivered
Stage 19B8b12: resolution/quality-aware MACRO adaptive disk budget and precomputed aperture coordinates. Automatic default: High up to FHD 48 taps max, above FHD through UHD 24, above UHD 12; Medium up to FHD 24, above FHD 12. Small radius <=3 px uses 12 even sites, odd sites fade in at 3..6 px where admitted, rotated extra group 8..16 px where admitted. MaximumQuality override preserves 24/48 sampling at any extent, Economy caps at 12; explicit LegacyRings/UniformDisk stay 24. Static 48-point equal-area table shared numerically by C++ and shader, removing disk per-tap trig and radial sqrt. Reuses existing uniform lanes, passes, textures and history. Preserves native colour/depth pairing, foreground rejection and normalized weights. Stats report encoded maximum, not observed GPU samples or time. CPU policy/geometry tests and actual native matched economy/max checker fixture authored; optional AIVERSE_MACRO_BOKEH_BUDGET_REVIEW=1 adds real FHD and 4K captures. Fixed prior fixture's invalid Capture field reference. Source structure checked; native build, shader compilation, physical GPU and catalog NOT RUN.

## Architecture and API
- `MacroFocus.h`: `MacroBokehBudget` and pure `planMacroBokeh` based on actual native width/height and high-quality flag. No integer area overflow (64-bit product). No GPU timing governor or synthetic FPS. Authored maximum/economy override applies to AdaptiveDisk only. Legacy and Uniform retain explicit 24 taps.
- `PrismaMacroFocusShaders.h`: a shared numerically generated table of 48 constant disk offsets, backend-appropriate constant array syntax. Even first group of 12 covers all radii; admitted odd sites cross-fade from radius 3 to 6, extra rotated group from 8 to 16. Off-screen and invalid-depth rejection and alpha unchanged. No new resource, pass, sample texture or persistent history. Legacy path retains trigonometric ring calculation.
- `Prisma.cpp`: uses depthInfo.w for max taps and focus.w for compact policy; the latter is overwritten with response alpha only in the copied meter uniform. Stats publish actual admitted cap, budget and compact flag after successful gather. MaximumQuality retains 24/48 groups; no claim of bitwise identity to old trig-generated coordinates. Native 24px radius cap unchanged.
- At 3840x2160 High the worst-case non-centre tap-loop bound drops from 398,131,200 to 199,065,600 iterations per fully defocused frame; not actual work, GPU timing, or bandwidth. Foreground early-out and rejected taps reduce real work; dynamic branch divergence and constant indexing need GPU measurement.

## Verification
Authored CPU checks for FHD, UHD, 8K, Medium, invalid dimensions, override, 12/24/48 transitions and disk moments. Native matched checker uses 12/48 override, checks source HDR/D32 equality, sharp foreground and actual far defocus; strict marker mandatory. Optional native FHD/UHD captures log encoded caps, not GPU timing. Corrected prior test's invalid `Capture::macroFocusReferenceRadiusPixels` access to `macroFocusRadius`. Structural anchors/manifest validated; C++ build, shader compile, physical Metal/Vulkan, catalog, visual assessment and measured speedup NOT RUN. No main merge.

## Next
Run focused CPU/material/ICB acceptance, then optional FHD/4K captures and measured GPU timings on Mac. Future: true view-timing hysteresis if warranted, non-native/upscaled or transparent depth, GPU LOD/cut identity.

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
- `docs/handoffs/macro-stage19b8b12-prisma-bokeh-budget-2026-12-01.md`
