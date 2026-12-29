# Handoff: what trees on the device need and what the ways cost

2026-12-29, landed in `claude/project-thread-85kgdi`: 8a40a409cc. Written after the stage, from its commits, `docs/fledge/core.md` and the full test run.

## Done

- `morton_routes.fdg` says what a tree needs after a change and when a trial may start; `route_costs.fdg` keeps measured costs and prefers a way only after measurements.

## Results

- 300,000 random steps, trials, measurements and choices gave the same bits as the C++.
- C++ / Fledge, us: a step of 16 boxes 1.1 / 1.1, 512 38 / 17, 4096 378 / 142; a choice without a step 0.000 / 0.009.
- Full run on Linux x64 at 37ee8644ff (whole set: 1514 of 1543 passed). Passed here: `spatium_morton_batch_trial_budget`, `spatium_morton_batch_workload`, `spatium_morton_bvh`, `spatium_morton_delta`, `spatium_morton_maintenance`, `spatium_morton_measured_route`, `spatium_morton_snapshot_policy`.

## Not run, open

- Real graphics cards, Metal and WebGPU.
- Windows (MSVC), iOS, Android and the web at these commits.

## Next

- `strata_trials.fdg` uses both.
