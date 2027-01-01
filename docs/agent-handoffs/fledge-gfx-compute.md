# fledge-gfx — stage 5: where the algorithms of the catalogue run

Owner: render. Branch `claude/project-thread-js72uj`, into `claude/project-thread-85kgdi`, target `6.0.0`.

The decisions of `engine/compute` are Fledge code: `engine/fledge/compute_policy.fdg` has the estimates, the switches between CPU and GPU,
the log and the averages of the profiler. `ComputePolicy.h`, `ComputeProfile.h` and `ComputeRuntime.h` keep the types and the counters that
threads write, and call `engine/fledge/ComputePolicy.cpp`.

Compared with the C++ before it: 60 random runs of 1500 frames choose the same, 3840 switches among them. `ComputeRuntime::frame` takes
4.3 microseconds, 16.9 before.

Run on Linux x64, GCC 13, Release: `compute_policy`, `compute_profile`, `compute_twin_catalog` pass.
Not run: macOS, Windows, web, Android.

Next: `TwinBench.h`, `ComputeReport.h` and the catalogue move together with the programs that call them.
