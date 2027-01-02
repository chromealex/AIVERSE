# Measure the native and standalone match without timing output bias
Apps, claude/project-thread-85kgdi.
Implementation 26c214cb08.


## Method

The two implementations sample sim.step with --tick-times. Native formats
the times after the loop, while the standalone CLI formats each sample
during the match. Compare sim= from an uninstrumented run and tick samples
from a separate execution. Require identical summaries, complete checkpoint
logs and consecutive tick numbers. Warm once, alternate runner order, and
fail on a higher median mean-step time or a higher median loop time.
The small comparison tests passed 5/5, including differing checksums,
invalid build modes and conflicting timing metrics.

## Baselines

Release ARM64 on the same host, deterministic, -O3 -DNDEBUG, fast math off.
The current build explicitly disables FP contraction as well. CMake settings
were compared before measurement. The final C++ system revision b4979a18f4
had stale generated declarations in Figures. The preceding generated revision
257968fad3 built successfully. The compared revisions have no changes in
apps/headless, engine/game, engine/sim or the benchmark project.
The native target from 28544c3ddb already runs match systems across a
language boundary. It was much slower, so it is insufficient as a baseline.

## Initial candidate

257968fad3 versus the standalone sources through 4f059c4f07 before further
optimization. Seed 1, one worker, four measured pairs after warmup,
15 simulated seconds (300 ticks), no checksum differences. Each time is
a median across the four runs.

| Map | C++ us/step | Fledge us/step | C++ loop ms | Fledge loop ms |
| --- | ---: | ---: | ---: | ---: |
| n100_idle | 22.47 | 18.26 | 14 | 12 |
| n100_state | 116.25 | 36.47 | 42 | 17.5 |
| n100_data | 115.85 | 24.50 | 42 | 14 |
| n100_field | 888.58 | 95.14 | 362.5 | 37.5 |
| n100_read | 85.25 | 20.74 | 32.5 | 12 |
| n100_unit | 107.98 | 66.88 | 40.5 | 26 |
| n100_order | 153.73 | 252.42 | 53.5 | 82 |
| n1000_near | 476.17 | 527.49 | 146 | 168 |

The command correctly failed on order and near. A separate 600-tick check
against the previous standalone build also found regressions in state and
field after adding script diagnostics. Check these again with scalar leaves
and dirty slot tracking. Profile movement and radius queries before enabling
the benchmark in AUTO. This comparison does not certify other maps, CPU
architectures, languages or float builds.
Progress 31.3% switched, 57.8% written.
