# MACRO Stage 19B8b8 — PRISMA Macro Focus

Branch: `feature/macro-microgeometry-20261130`; parent: `c8cf918359fc1ab90f99959060683eba16c248e1`.

## User requirement
Stronger distant blur as MACRO detail increases, like shallow depth of field / tilt-shift, while the nearby microgeometry stays sharp.

## Delivered
Stage 19B8b8: PRISMA MACRO Focus, a presentation-only far depth-of-field effect driven by the highest actually submitted logical MACRO tier and metric camera projection. Enable globally with AIVERSE_PRISMA_MACRO_FOCUS=1 or per view with Prisma::setViewMacroFocus. Base off, MACRO1/2/3 radius caps 25/60/100% of authored max (default 18 px, hard cap 24 px), smooth zoom scaling and narrowing metric sharp interval. GPU centre-D32 autofocus by default; sky uses camera target; positive focusDistanceMetres fixes focus. Depth-aware far taps cannot blur the focal plane/foreground. HDR pass runs after canonical temporal/receiver history, before bloom; aligned current native depth sampling even with temporal jitter. Reuses existing size-owned DoF colour target/scratch depth, no new geometry, selector, readback or persistent colour history. Authored DoF/tilt-shift and LENS override take priority; initial contract native-size HDR only, skips oblique projection, motion blur, upscaling and unsupported RHI. CPU policy tests, actual near MACRO/far checker HDR/D32/display/history oracle and strict evidence marker authored. Build, shader compiler, physical GPU and catalog NOT RUN.

## Architecture
- Renderer3D publishes a lens-only MacroFocusFrame in PostFrame: actual highest submitted logical tier, focal target depth and projection scale. This is a conservative submitted-source hint, not a GPU visibility measurement. No ECS or geometry changes.
- MacroFocus.h is a pure CPU policy shared with acceptance. Default radius 18 px, cap 24 px. Tier weights 0/.25/.60/1, square-root screen-scale ramp, metric focus range floor. Per-view settings override environment; explicit enabled=false is respected.
- PRISMA owns the existing size-cached DoF target. A distinct optional linear HDR shader samples actual D32 in a far-only gather. GPU centre-depth autofocus avoids readback, camera target is the sky fallback; fixed focus is supported. Preserve foreground pixels, reject near/focal-plane taps, preserve alpha. Initial autofocus is stateless (no smoothing or asynchronous readback).
- Encode after the canonical sharp temporal/receiver history and before bloom. When temporal jitter resolved colour, depth taps use the matching current jitter UV. Native sampled D32 is not attached as writable depth. Check resource and pipeline admission; failed optional pass keeps prior sharp src.
- Existing authored DepthOfField, TiltShift, or LENS override wins. No new render path for unsupported native size/HDR or oblique projection. No default changes to existing projects.

## Controls
```sh
export AIVERSE_MACRO_AUTO_DETAIL=1
export AIVERSE_PRISMA_MACRO_FOCUS=1
```
Per-view API: `Prisma::setViewMacroFocus(id, settings)`, `clearViewMacroFocus(id)`. Default radius caps before zoom attenuation: MACRO0=0, MACRO1=4.5 px, MACRO2=10.8 px, MACRO3=18 px. Stats expose actual host-encoded pass and CPU reference values, not measured autofocus distances.

## Verification authored
- CPU monotonic tiers, projection scaling, far-only factor, fixed focus, invalid input and opt-out.
- Native material test actual far checker/near MACRO geometry for tiers 0–3; verifies stronger encoded radius, changed far colour and reduced far edges, exact foreground and unchanged raw HDR/D32 and canonical history. Evidence parser requires pass marker.
- Structural checks only. Native compilation, shader compilation, physical Metal/Vulkan, performance and catalog NOT RUN.

## Targeted acceptance
Use Stage 19B8b7 / 19B8b6b native commands with updated HEAD. Build material CPU and real Renderer3D material fixtures, run `macro_renderer_materials(_pooled)?_metal`, `macro_renderer_icb_metal`, and `macro_renderer_materials_vulkan` where supported. The macro-focus test enables its own view policy, so it does not depend on global flags. Check `python3 tools/macro/test_verify_ctest.py` and skill catalog.

## Remaining
GPU LOD/cut history identity, broad heterogeneous ICB and GPU single native receivers remain unadmitted. Lens autofocus smoothing and non-native/upscaled/transparent-depth cases are future work. No main merge.

## Changed paths
- `engine/render/Renderer3D.h`
- `engine/render/Renderer3D.cpp`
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
- `engine/render/MacroFocus.h`
- `engine/render/PrismaMacroFocusShaders.h`
- `docs/handoffs/macro-stage19b8b8-prisma-macro-focus-2026-12-01.md`
