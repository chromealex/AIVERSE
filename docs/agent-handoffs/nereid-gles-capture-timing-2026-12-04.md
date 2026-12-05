# NEREID GLES capture timing — 2026-12-04

Base e9d534b4d875d96adb47122c699d314f45a1711c, branch codex/nereid-fragment-profile-dec04.

The prior renderbench could not report GLES GPU elapsed intervals: GLDevice::timeGpuFrame was desktop-only. This stage adds native EGL EXT_disjoint_timer_query behind AIVERSE_GLES_GPU_TIMING=1. It requires the exact extension, all entrypoints and nonzero elapsed counter bits. Bounded queue, one open frame query, no busy-wait or blocking result read, original tags returned even when invalid; disjoint and errors invalidate pending/current results. No GLES scope timer or copy-only timing claim. Desktop and WebGL branches unchanged. Default off.

Renderbench labels the actual GLES query method. verify_nereid_ocean_lod.py --capture-transfer-profile enables the timer for paired native/fullscreen launches, requires at least three pairs, matched executable/driver/profile/presentation metadata, exact final pixels, same geometry, and positive finite GPU samples for every measured frame. Reports p50/p90, separate CPU distributions and paired GPU savings. Missing/invalid samples fail strict profiling; ordinary --capture-transfer-ab stays a visual/counter gate. A negative saving is valid evidence, not an automatic promotion. Whole measured render interval includes submission gaps and is not GPU busy time or copy-only cost. Physical GPU identity and external thermal/power conditions must still be independently documented.

Run:
```sh
python3 tests/render/verify_nereid_ocean_lod.py --self-test
python3 tests/render/verify_nereid_ocean_lod.py "$BUILD_ROOT/aiverse_renderbench" "$OUTPUT_ROOT/capture-profile" 5 --capture-transfer-profile
```

Actual checks: source inspection; local git ls-remote failed DNS (github.com), no EGL/GLES development headers or repository checkout. New Python synthetic checks and native timer smoke coverage are committed but not executed here. No performance number or Auto approval. Pending native build, CTest, renderer A/B and actual-device profiling; main remains unchanged.
