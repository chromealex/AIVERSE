# GPU process exit on Galaxy A05s • 2026-12-04

Head 5f48271f72fae6c8cd7dd5242d1d48ddb07a4692. Results in docs/evidence/android-exit-a05s-20261204-results.json. Runtime sources in engine, apps and platform matched between the original package base 64f73028a and 8714126bc. No product, API or save changes.

On SM-A057F the uninstrumented GLES and Vulkan runs both rendered 90 frames and exited without a forced stop. Android reported reason UNKNOWN and status zero. For four more runs, instrumented only a generated QA copy of engine/platform/android/{GpuExit.h,PlatformAndroid.cpp}. Added log markers for the shutdown callback, device reset, atexit and immediate exit. On two runs a test flag made the result of the completed idle wait fail. Each 36-frame control produced callback, device release and static teardown in order. Each simulated failure logged the retained owner graph and immediate exit with no teardown markers. No actual GPU hang or device loss was induced. Verified log sequences, removed the temporary app and checked that all five empty debug properties were restored.

Previous CTest android_gpu_exit passed in the integrated suite. Next repeat on the older Galaxy S7 called out in docs/features/android-gpu-exit.json before claiming coverage of that device. Do not generalize the A05s measurements to the S7.
