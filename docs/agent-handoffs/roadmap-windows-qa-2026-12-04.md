
## Windows object compilation • 2026-12-04

Head fadd8d0588c3bc2566d7ee3427c97844037984f2

- docs/features/lens-shoulder.json
- docs/features/studio-forest-stream.json
- docs/features/traversal-presentation.json
- docs/features/warcraft3-world.json
- engine/render/OpenXrStereo.cpp

MinGW-w64 C++20 initially rejected undeclared IUnknown in OpenXR 1.1.49 and needed the Studio Lua include directory. After the fix, x86_64-w64-mingw32-g++ -c passed for OpenXrStereo.cpp, GfxGL.cpp, PlatformWin32.cpp and Studio win/Main.cpp with and without AIVERSE_WITH_VULKAN using WebView2 1.0.3485.44 (package SHA matched CMake). Partial compliance 20 manifests, zero structural errors. No ABI or save changes. Still need full Windows link, device runtime and headset, and strict readiness.

## Camera persistence • 2026-12-04

Head 5d67d61ba767b45a395d0731e7291c5b8655720f

- tests/render/camera_behavior.cpp

Mac clang++ -std=c++20 -arch x86_64 with the Debug libaiverse_engine.a and tests/render/camera_behavior.cpp passed camera_behavior: OK. Checks an ECS target facing +X, immediate wall clearance fallback, and shoulder mode, distance and negative offset after a JSON save/load. No runtime change. Next exercise Studio and the Mac merged tree.
