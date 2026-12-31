# Project script hook differential runner

Base `d60f76851d` merged as `b87a0ea73f`. Registration `e1620c8a1c`.
Test `8e2917f815`. Last project measurement was 31.4% switched and
59.1% written. This stage supplies a failing integration test ahead of
the Fledge implementation.

## Invocation

```sh
python3 -B tests/tools/fledge_project_hooks.py "$CPP" "$FDG" --repeat 3 --seconds 60
```

Omit --repeat to skip timing. Use the fixed-point runners. Each case
copies tests/checksums/games/triggerlab and adds one project source. No
checkout game files or installed projects are modified. The test compares
exact dispatch lines, complete checkpoint logs including the duplicated
final sample, .sav and .sav.ai. Each runner opens the other runner's save
from tick 20, checks the remaining log and callbacks, and plays the other
runner's replay through all three checkpoints. Replay is silent except
for the completion report.

## Reference

Two runs with the existing C++ OFF runner as both arguments passed.
Seed 1, workers 0, 60 ticks. The override replaces the standard schedule.
The direct start call schedules tick 600 at simulation tick zero, spawning
eight units. A tick callback includes tick zero. An every(1, ...) timer
first fires on tick 20. Both repeat at ticks 20 and 40 after resuming.
The start callback does not repeat.

| Script | Dispatch payloads | Final checksum | Commands |
| --- | --- | --- | ---: |
| scripts/std/triggers.lua | 0 through 55 by 5 | b0a4de8cf5259843 | 16 |
| scripts/direct.lua | 600 | 16ccb5f4a2dedd69 | 15 |
| scripts/tick.lua | 0, 20, 40 | 5f720032855d3bc0 | 16 |
| scripts/every.lua | 20, 40 | 5f720032855d3bc0 | 16 |

The optional timing path checks the final checksum on every invocation.
With one warmup and three timed pairs at 60 game seconds, the first C++
column gave median whole-process times of 2747.90, 1795.63, 1779.59 and
1762.78 ms respectively. The second column also ran C++ for this harness
check. There is no Fledge speed result at this point.

The existing standalone Fledge binary exited 2 on the override. Separate
probes on all four scripts gave the same error, “the project needs compiled
rule scripts”. Next run the command above with the newly built project
script implementation. Keep the negative result until the full comparison
passes.
