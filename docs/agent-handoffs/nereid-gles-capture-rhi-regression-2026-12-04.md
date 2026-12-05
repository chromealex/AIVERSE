# NEREID production GLES capture transfer regression — 2026-12-04

Base: d0949acc254a403cc346f2c53e6cc4810e866a0a, branch codex/nereid-fragment-profile-dec04.

## Scope
Added an opt-in Linux EGL CTest linked against the actual GLDevice implementation (same standalone linkage pattern as lumaweave_gles_compute). No runtime shader, ECS, renderer policy, approval list or rendering defaults changed. The previous isolated blit experiment is not a substitute for this gate.

The test allocates RHI color/depth targets, creates four nonuniform quadrants, invokes Device::copyColorDepth, then opens the destination with both clear flags false. Independent GLES integer-render-target sampling encodes color and depth float bits and compares every pixel; source values are checked against known quadrant data. It covers odd and production-sized targets, RGBA8 and advertised RGBA16F, cached FBO reuse, deliberately dirty scissor, active-pass/outside-frame, alias, missing target, size, format, comparison and non-render-target rejection. RGBA16F is reported separately when unsupported; an unavailable ES3 context is a failure, never a successful skip.

## Run
```sh
cmake -S . -B "$BUILD_ROOT" -DAIVERSE_BUILD_TESTS=ON -DAIVERSE_GLES_CAPTURE_GPU_TESTS=ON
cmake --build "$BUILD_ROOT" --target aiverse_gles_capture_transfer_test -j
ctest --test-dir "$BUILD_ROOT" -R '^gles_capture_transfer$' --output-on-failure
```

Actual result this stage: source inspection and connector write only; no native compilation or execution. The runtime environment cannot resolve github.com for local checkout. The CTest is pending, not passed. Still required: full renderer A/B and fallback, MSAA/mip/compute-specific rejection coverage, LENS/PRISMA overlays, physical GPU timings, skill catalog and Mac gates. Keep automatic capture approval empty; no merge to main.

Changed paths: CMakeLists.txt, tests/render/gles_capture_transfer.cpp, this handoff.
