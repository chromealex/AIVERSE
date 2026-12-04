# NEREID LENS / PRISMA native integration gate — 2026-12-04

Base 0178b8ec7295c0694b590787b95c1a55aae0cd0d. Same branch codex/nereid-fragment-profile-dec04.

Added a dedicated opt-in Linux EGL CTest through production Renderer3D, CameraModelSnapshot, CameraRenderTargetPool and Prisma. It freezes presentation time, disables unrelated wave/optics experiments and independently selects shader or native capture transfer. Three camera submissions per frame: primary, identical replay, different yaw. Next frame resizes only camera 2 from 160x120 to 127x65. Same geometry snapshot contains opaque mesh, actual ranged water submission and translucent triangle. Requires actual capture telemetry, water draws, camera isolation, per-view counter reset, replacement target handles, exact final RGB comparison in SDR and HDR, actual PRISMA DoF report, and GPU completion. No SSR/MACRO capture demand or automatic acceptance changes. The test deliberately fails if HDR or actual native transfer is unavailable; capability is not silently treated as success. The test exercises direct LENS snapshot/pool and PRISMA APIs, not a complete ECS game host or Metal path.

Run:
```sh
cmake -S . -B "$BUILD_ROOT" -DAIVERSE_BUILD_TESTS=ON -DAIVERSE_GLES_CAPTURE_GPU_TESTS=ON
cmake --build "$BUILD_ROOT" --target aiverse_gles_capture_transfer_test aiverse_gles_capture_lens_prisma_test -j
ctest --test-dir "$BUILD_ROOT" -R '^gles_capture_(transfer|lens_prisma)$' --output-on-failure
```

Actual checks: source inspection and connector commit only. Native compilation, EGL execution, final-image parity, physical device performance, skill catalog, full Mac acceptance and merge not performed. No local working checkout is available in this chat. Next run the new CTest on a native Linux GLES host, fix failures before promotion, then measure paired native vs fullscreen on actual Adreno/Mali with renderer timing and exact frame captures. Changed paths: CMakeLists.txt, tests/render/gles_capture_lens_prisma.cpp, this handoff.
