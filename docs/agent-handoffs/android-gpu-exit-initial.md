# android-gpu-exit — 2026-12-03

feature/aiv292_mobile_museum on 2ce8554e8. Android checks device health and idle before final teardown. On failure NativeActivity retains the entire GPU owner graph until process exit and bypasses static destructors. Vulkan stops counting frames on device loss.

Scope: CMakeLists.txt, engine/platform/android/GpuExit.h, engine/platform/android/PlatformAndroid.cpp, tests/android_gpu_exit.cpp. No public API or save format change. See the mobile integration handoff for the code revision, checks and remaining platform work.
