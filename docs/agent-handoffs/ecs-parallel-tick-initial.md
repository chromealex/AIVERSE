# Parallel gameplay tick: initial handoff

Date: 2026-12-25. Base: main 20c17dff94. Branch: `claude/ecs-parallel-tick`.

## What changed

- `Simulation::setWorkers` lends a host's `WorkerPool` to the simulation. The client and the headless runner attach one
  (headless: `--workers N`).
- `MapGrid` keeps no state of a search: it lives in `PathSearch`. `openPath` answers short cases and refreshes derived
  data on the caller, `solvePaths` runs the searches on the threads. `findPath` uses the same two parts.
- Orders and stuck units ask for paths together (`GameCore::flushPaths`); the paths are handed out in request order.
- Avoidance, separation, target search and vision compute on the threads and commit in the serial order.
- Rules for code on the threads: `docs/agents/ecs.md`, section "Parallel parts of the gameplay tick".

## Results

macOS 27.3 ARM64, 28 hardware threads, Release, bots, seed 3, `--profile` (time of all systems per tick). Other programs
were using part of the CPU.

| Battle | Base | 0 workers | 7 workers | 15 workers |
| --- | --- | --- | --- | --- |
| 1000 units, 800 ticks, 3 runs | 10.97-11.06 ms | 10.32-10.34 ms | 2.32 ms | 1.86-1.87 ms |
| 3000 units, 240 ticks, 2 runs (base and 0: 1 run) | 102.5 ms | 99.1 ms | 15.4-17.9 ms | 9.7-10.1 ms |

Final checksums equal the base in every run. Template games have few units and take 0.01-0.2 ms per tick before and after.

- `parallel_tick` (new CTest): pass. Checksums per tick with 0, 1, 3 and 7 workers over 8 rule sets, restores with deep and
  copy-on-write snapshots, `skirmish` and `planets` with bots, 1600 grid searches against `findPath`.
- The same test under ThreadSanitizer: pass, no reports.
- 36 template games, 40 game seconds, base against 0 and 11 workers: equal. Restore check with 11 workers: pass in 35;
  `perk_arena` crashes in the restore check, and the base does the same.
- `aiverse_tests`: 280927 checks, 0 failed (base: the same).
- `ecs_only_engine`: zero findings.
- `./run-tests.sh --quick` at 5fd4520a92: 1080 of 1088 pass, 7 skipped, 1 failed. `nereid_sea_renderer` fails on the base too:
  its Metal shader "waves sea levels" does not compile with the installed Metal compiler.

## On 5.2.0

Branch `claude/ecs-parallel-tick-5.2.0`, base 5.2.0 6731acc7ec. One conflict: the usage text of `aiverse_headless`.
macOS ARM64, Release, against plain 5.2.0:

- Battles of 1000 units (800 ticks) and 3000 units (240 ticks) with 0, 7 and 15 workers: checksum logs equal.
- 36 template games, 40 game seconds, 0 and 11 workers: equal. Restore check: pass in 35, `perk_arena` crashes on both.
- `parallel_tick`: pass. `aiverse_tests`: 280932 checks, 0 failed on both.
- `ecs_only_engine`: pass.
- Speed was not measured again: the computer was busy with other builds.
- NOT RUN on this base: the full CTest suite, ThreadSanitizer, other platforms.

## Whole systems side by side: not done

By the declared accesses no two neighbouring systems of the tick are free of conflicts. Without `GameState` in the
comparison only `gameplayClock` and `economy` are. 24 of 45 systems change the structure of the World.

## NOT RUN

Windows, Linux, Android, iOS and web builds; `./run-tests.sh --full`; a match in the client window; a lockstep match over the
network. Speed on phones is not measured.

## Left serial

Planet movement, separation and vision; the server, the bots runner, editor operations and headless replays attach no pool.
