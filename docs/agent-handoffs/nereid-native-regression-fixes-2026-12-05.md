# NEREID native regression fixes — 2026-12-05

Tested code 56d9cf4b7aaab4a61ed78a7aac1648289a731237. Previous metadata HEAD d0b0b200156b2ae8aea10c712035583294453d53. Branch codex/nereid-water-governor-dec05.

## Executed evidence

[Native GLES run 47434300851](https://github.com/chromealex/AIVERSE/actions/runs/47434300851), completed/failure. Job 145395559594: configure, all 19 requested test-target builds, renderbench build, Python self-tests and skill catalog PASS. 18 of 19 CTest cases passed, including renderer contract, actual GLES ripple GPU cull/selection, attachment transfer, wave/wake/foam/ripple image gates. LENS/PRISMA capture failed at "actual compact atlas route"; earlier non-atlas native/shader captures executed. Transition visual harness failed before reading a report (FileNotFoundError); no visual acceptance claimed.

Independent isolated shader test executed in Linux container: copied exact GLSL helper nereidDiscMorphPosition from Shaders.h (blob 919ae0bb6de0a75b2e7cb1f41e243018657b31b0). OpenGL 4.5 core Mesa llvmpipe 25.0.7, transform feedback with independently generated 64-segment twice-subdivided radius-16m fan; all 641 vertices across nine smoothstep factors (5769 vertex results) matched piecewise affine coarse/fine interpolation within 9.62083053e-7 m; 9216 positive winding checks. This is a helper-level native software GL execution, not integrated GLES/Metal or exact repository test.

## Fixes authored

- LENS fixture explicitly enables mobileShadowFilter for all comparison routes, requires mobileSingleCompare, disables external shadow overrides and optional compute selection/cull to isolate compact CPU atlas. The actual compact route and exact image equality assertions remain unchanged. Print diagnostics before failure.
- Native Linux renderbench requires X11; XOpenDisplay failure returned platform code 1 but the executable ignored that code. Propagate it, and log startup failure on missing report. Use Xvfb for CI visual test, EGL_PLATFORM=x11 for that subprocess; preserve surfaceless EGL for native CTest. Actual previous render.log is not retrieved, so the platform startup cause is supported by source and missing display, not direct log confirmation.
- Keep existing image thresholds. Rerun CI before any integration; native Metal, physical GPU timings, merged Mac gate and both-direction image coverage pending.

Changed: tests/render/gles_capture_lens_prisma.cpp, apps/renderbench/main.cpp, tests/render/verify_nereid_governor_transition.py, tools/nereid/validate-gles-capture.sh, .github/workflows/nereid-gles-capture.yml, docs/features/nereid-ocean-acceptance.json, docs/agent-handoffs/nereid-native-regression-fixes-2026-12-05.md. No new production feature, no main merge.
