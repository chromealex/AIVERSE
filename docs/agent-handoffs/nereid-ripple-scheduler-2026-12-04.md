# NEREID adaptive ripple CPU/GPU scheduler — 2026-12-04

Base c1c2d40759323ae5db35e351339d24547fc9864c; branch codex/nereid-ripple-scheduler-dec04.

Added pure workload routing policy with explicit off/auto/adaptive/on modes (1 and 0 backward compatible). Auto requires an exact-device evidence list, currently empty. Adaptive is explicit experimental opt-in; force GPU bypasses heuristics only, not safety/capacity/fence checks. Inputs: source events, exact distinct query keys, eligible and actual dispatch rows, free fenced slot, optional host-supplied measured CPU/GPU busy fractions. Conservative provisional thresholds and transfer estimate documented; no measured performance claim or invented load. GPU saturation and sparse/expensive dispatch prefer CPU. Deferred fallback remains exact double-based, no ECS change. Renderbench publishes decisions and cost telemetry. Optional load is per-view and reset at beginScene, not automatically measured by renderer. Existing atlas opt-in required.

Added pure policy CTest (1000 Cartesian safety combinations plus explicit route/pressure/transfer assertions). Native build and GPU tests pending. No device approval, no main merge. Source edits and connector push only. Next: feed backend-confirmed timing data and calibrate thresholds against native A/B before Auto enable.

Changed: engine/render/{NereidRippleScheduler.h,NereidRippleAtlas.h,Renderer3D.h,Renderer3D.cpp}, apps/renderbench/Bench.h, tests/render/nereid_ripple_scheduler.cpp, CMakeLists.txt, CI/runner, ocean-lod documentation and this handoff.

## Executed standalone verification

Compiled the exact committed scheduler header and test with `c++ -std=c++20 -Wall -Wextra -Werror -fsanitize=undefined`. Local Git blob hashes matched GitHub: header `9eca881209074784db43bcf0d0db3e3e1b3cb93c`, test `543413689eecb3f6f90fc495be34e773c196f5cd`. Execution: PASS ripple scheduler 1000 policy combinations, plus explicit mode, capacity, pressure, upload and unknown-load assertions. This is not a full engine build or native GPU acceptance. CI run 47424143031 is on source SHA fbfbacb28f09f07600bb4d12e6cd57bad27d46af.
