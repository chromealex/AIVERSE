# Limit parallel Android compile jobs by memory

aiversebuild `--target android` runs `gradlew assembleRelease`. The NDK CMake/ninja build then starts one clang per core, and `--jobs` was not passed to it. On a Windows machine with 32 cores and 32 GB, the build failed with `LLVM ERROR: out of memory` in 15 translation units.

Implementation paths: tools/aiversebuild/main.cpp.

- The Android Gradle CMake arguments now carry `-DCMAKE_JOB_POOLS=compile=N;link=1`, `-DCMAKE_JOB_POOL_COMPILE=compile` and `-DCMAKE_JOB_POOL_LINK=link`.
- N = `--jobs` when given. Otherwise about one job per 5 GB of physical memory, at most one per core, at least 1. The memory comes from GlobalMemoryStatusEx (Windows), hw.memsize (macOS) or sysconf (Linux).
- Other targets keep using `--jobs` as before.

Verification at 17d9a2769 (PR 293): Windows 11, 32 threads, 31.7 GB, `aiversebuild --target android` for skirmish@1.0.0 built the APK for arm64-v8a and x86_64 with 6 compile jobs in 24 min, no out of memory; `--generate-only --jobs 3` wrote `compile=3`. The Linux `sysconf` branch compiled with gcc 14 `-Wall -Wextra -Werror` in a test file. The macOS and Linux memory queries are not exercised; the macOS build was not run.
