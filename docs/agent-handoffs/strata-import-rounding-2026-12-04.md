# glTF cook identity, 2026-12-04

Source 77dcd79fb97842bbd0b19fe05cc221e4837e9874. Paths CMakeLists.txt,
tests/render/strata_cooked.cpp, docs/features/strata-unlit-render.json,
docs/devlog/systems.json and docs/agent-handoffs/strata-import-rounding-initial.md.

The exact original pack failed its vertex hash on the first arm64 Android
build. The application was still loading after 150 seconds when the test
was stopped to replace the test APK. The generated Android project with
-ffp-contract=off for ModelGltf.cpp alone loaded the same 732376-triangle
archive in 129.4 ms and displayed its first frame in 20392.8 ms.
No relaxation of signature validation. Previously cooked files made with
contraction may need a one-time rebuild. Content and serialization unchanged.

Release clang++ x86_64 -O3 -fno-fast-math -ffp-contract=off compiled
ModelGltf.cpp. Linked it with tests/render/strata_cooked.cpp and cached
Release libraries. strata_cooked OK including the glTF bit fixture, one-bit
normal change, parent and child key c313b936f77adbca. git diff --check passed.
Android Studio Gradle 8.10.2 offline :app:assembleRelease arm64 succeeded.
The isolated test host selects the renderer and fixed flight via app-local
settings. GLES summary 1200 frames 12.2 fps at 1200x540. All frames above
33 ms. Next check Vulkan, record both logs, then gate the combined tree.
