# Parallel tick at native scale and pending avoidance on rollback

Implementation 77703c4e44.

Base `8833eb9fa1`. Shared progress 31.3% switched and 57.6% written.

## What failed

The complete fixed grid matrix passed. In the full mixed-order test,
pipelined avoidance diverged on tick 81 after restoring tick 80. The
first eager continuation had the right checksum, then the second gave
4af0680c796b9f72 instead of 60d8552fb68570a8. The moment had captured
the previous plan without solving the current pending batch.

`engine/game/GameCore.h::prepareSnapshot` calls collectAvoidance, like
the save path. In `engine/fledge/game/match_run.fdg`, _keep_world now
asks the same Fledge avoidance owner to collect the pending job into
Mobile.plan before crossing.save copies the world. That covers both
eager capture and first write to a shared moment. The transient job
is not part of the archive. The reduced test now runs pipelined as
well as ordinary movement, checks for a real pending job before the
checkpoint and requires restored plan ticks.

## Native comparison

Compiled a temporary C++20 probe on the build volume with the existing
parallel_tick target's compile and link settings. Kept the original
runGrids, start, orders and serial reference loop in
`tests/game/parallel_tick.cpp`. For the serial oracle, replaced the
remaining runScene comparisons with Hasher.u64 on each checksum in order.
Used the same accumulation on every twentieth template sample starting
after the first step, with zero workers. All four 200-job rounds on each
of 60x60 and 300x300 passed the C++ grid checks including HPA statistics.

| Scene | Serial C++ digest | Serial standalone fixed digest |
| --- | --- | --- |
| crowd | b8117c219b536d48 | b8117c219b536d48 |
| cliffs and sight | b8117c219b536d48 | b8117c219b536d48 |
| nearest goals | c291e64afcaa941f | c291e64afcaa941f |
| navigation mesh | 8bb6ca01e0748445 | 8bb6ca01e0748445 |
| big map | f4693df1e78e7005 | f4693df1e78e7005 |
| queued searches | 7615e4c78088e994 | 7615e4c78088e994 |
| pipelined avoidance | a6769dc9c53b761d | 5f9b996c2bbe8cec |
| overkill | 77c86b3f92933ab4 | 77c86b3f92933ab4 |
| skirmish, 1200 ticks | 406b275107334b6d | 406b275107334b6d |
| planets, 600 ticks | 6d4aad1d110a19cc | 6d4aad1d110a19cc |

The test pins the seven matching fixed scene digests. The two installed
templates are external data and may change separately.

## Why one hybrid reference differs

The original movement code at
`fa3588b7fe^:engine/game/Avoidance.cpp` retained the job between ticks,
called collectAvoidance and used the plan for the current tick. The
current C++ executable runs movement through a temporary Fledge match
session. Simulation::settle returns state to C++ via MatchSession and
crossing.save. That transfer includes avoidance_job_seq and Mobile.plan,
but drops the in-flight job itself. An isolated diagnostic run discarding
the job before each step reproduced the hybrid executable exactly, both
the 160-tick digest a6769dc9c53b761d and the last checksum ae4a03e81b0016e5.
The regular standalone run retains the job and ends at 0b3e2f8947584d88.
The diagnostic intervention is absent from production and tests. No
bridge or native counter changes here. For the pipelined case the test
compares every worker count and continuation against real serial
execution and checks restored plan presence.

## Runs

Ran the pinned `fledge test --filter 'parallel tick mixed'` with a
temporary copy of the test as the engine package entry, using
`NEMI_PARALLEL_TICK=full` and the installed `NEMI_TEMPLATES_DIR`.
Both tests passed in fixed and both with `--feature float`. That covers
the 1,600 mixed grid requests, eight scene profiles, 0/1/3/7 extra
workers, eager and copy-on-write replay with changes in pool width, and
two template matches with 0 and 5 workers. The fixed full run was repeated
with the seven native digests pinned. The float checks compare within
one numeric mode and build.

Both reduced checks passed in fixed and float under the interpreter.
The original CTest telemetry problem is separate. This stage does not
change CMake, C++ or generated crossings. The next comparison for
pipelined avoidance needs a host retaining the job between ticks.
