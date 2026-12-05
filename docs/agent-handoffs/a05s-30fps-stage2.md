# a05s-30fps — stage 2 handoff: governor resolution rung, run-time render scale (Android)

Commit: edc2b7dafd (branch feature/a05s-30fps-dec05). Stage 1 (lite NEREID program): a48407b716.

## Device evidence that drove it (Galaxy A05s, main 43fb670dd APK, 09-ocean-bisect / 04 / 03 / 05 / 08, fps30 rule)
- GLES: only the NEREID wet ocean fails: 18.1 fps (wall 55 ms, GPU-bound). Rows: basecolor water 59.8 (vsync),
  render scale 0.4 -> 27.6, 0.333 -> 38.8 PASS, wave LOD 16.5, optics LOD 16.3, combined 15.9 (LOD programs cost
  more than they save), capture opt 17.9, shadows off 14.8 (leaves the mobile program), PRISMA off 17.9,
  lights off 18.8. Dry 59.9. STRATA GLES 36.5-37.0 PASS (05), 34.5 (03). Skirmish GLES 60 (03 rows only had 5 s
  measured: script fixed to 1500 frames).
- Vulkan: everything fails, 3-4x slower than GLES: skirmish 17.1 (03) / 21.7 (08), dry ocean 22, wet 4.4,
  STRATA 7.7-9.5 rising slowly over minutes. Diagnosis queued (10-vulkan-bisect, AIVERSE_VK_GPU_TIMING=1).

## What changed
- `render::QualityGovernor`: `setResolutionSteps(n)`, `kResolutionScales` {1, 0.8, 2/3}, `resolutionLevel()/Scale()`.
  Last step down / first step up; step up only if `windowMean * (s_up/s)^2 <= absolute bound / 1.1`; far over the
  bound (1.4x) after one slow window, jumping to the level that fits. Existing ladder unchanged when n = 0.
- `platform::setRenderScaleFactor(f)` / `renderScaleFactor()` (Platform.h): Android applies it between frames
  (applyRenderScale x factor; GLES surface follows its next buffer, Vulkan swapchain follows g_bufW/H); other
  platforms return false; `AIVERSE_RENDER_SCALE` disables it.
- `GameClient`: enables the rung on every map where the platform supports it, starts each map at factor 1, applies
  the scale with the tiers and prints it in `[quality]`.
- `tests/tests.cpp` `lighting_quality_governor_resolution`; `docs/agents/lighting.md` rule.

## Tests
- Container: the three governor TESTs (`lighting_quality_governor`, `..._absolute_materials`, `..._resolution`)
  extracted and compiled with g++ against QualityGovernor.cpp: 0 failures. `g++ -fsyntax-only apps/client/GameClient.cpp`
  clean. PlatformAndroid.cpp: not compiled here (NDK).
- NOT RUN: Mac build/CTest, Android build, device. Risk to check on device: GLES window buffer size change while the
  EGL surface lives (an earlier surface re-creation went black on Adreno; this path does not re-create it).

## Next
Branch APK (01 ACCEPT_REF skirmish) then 04 / 09 (expect `[gfx] screen ... render` lines and `[quality] down ...
resolution 0.667` on the wet map; screenshot not black) and 03 / 05 / 08. Vulkan: read 10-vulkan-bisect.
