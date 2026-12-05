# a05s-30fps — stage 1 handoff: exact lite NEREID mobile water program

Commit: a48407b716 (branch feature/a05s-30fps-dec05, merged with origin/main b33b06f70f before it).

## What changed
- `engine/render/NereidMobileLite.h` (new): mode parsing (`AIVERSE_NEREID_MOBILE_LITE=auto|1|0`), packet
  eligibility at the shader's own thresholds, order-preserving ripple packing.
- `engine/render/Shaders.h`: `AIVERSE_NEREID_MOBILE_LITE` guards in the GLSL `kLitFS` (no local flow texture,
  whitewater, cascade streaks, contact-wake probe loop, interior volumes, Studio visualizer; ripple loop
  breaks at the first empty slot). MSL and the default/mobile GLSL programs are unchanged.
- `engine/render/Renderer3D.{h,cpp}`: `mobileLitePipe_` built next to `mobileBlendPipe_` with the same LOD
  defines; translucent water loop switches program per packet (eligible -> lite, others -> mobile); ripples
  packed for lite draws; counters `nereidMobileLiteDraws()/FallbackDraws()`; logcat lines
  `[nereid] mobile lite program ready ...` and `[nereid] mobile lite route: ...` (first water frame).
- `tests/render/nereid_gles_parity.cpp`: `--mobile-lite` (exact parity), `--variant-profile` (throughput of
  fill / mobile / lite / lite+LOD / basecolor, back-to-back draws, interleaved rounds); mode 4 = gapped
  ripple/wake packets on still water. `tests/render/nereid_mobile_lite.cpp` (policy). CMake: `nereid_mobile_lite`,
  `nereid_gles_mobile_lite_image` (EGL opt-in block).
- `docs/nereid/ocean-lod.md` section, `docs/agents/feature-policy.json` mapping, manifest paths.

## Real test evidence (cloud container, Linux, Mesa llvmpipe EGL surfaceless; g++ -std=c++20)
- `nereid_gles_parity --mobile-lite`: PASS, exact on 1728 eligible images (hw/sw shadow compare, LDR/HDR,
  4 LOD program variants). A negative control (mode 3, local flow texture) fails as expected.
- `nereid_gles_parity` default parity: all rows peak=0 (run before the change, unchanged paths).
- `nereid_mobile_lite` policy test: PASS. `g++ -fsyntax-only engine/render/Renderer3D.cpp`: clean.
- llvmpipe `--variant-profile`: lite = mobile within noise (CPU rasterizer: no register/occupancy effect;
  not indicative of Adreno). Component strip on llvmpipe (indicative instruction weight only): waves, the
  16-step ripple loop, macro patches, shadow and optics are the largest parts.
- NOT RUN: Mac build/CTest, Android APK, Galaxy A05s device numbers. No performance claim yet.

## Next
Device: run `nereid_gles_parity --mobile-lite` and `--variant-profile` on the Adreno 610 (NDK, like script 06),
then 01 (ACCEPT_REF, skirmish) + 04 + 09 on this branch: lite vs `AIVERSE_NEREID_MOBILE_LITE=0` on the wet map.
Then, per the 09 bisect: render-scale step and/or the existing wave/optics LOD approval for Adreno 610.
