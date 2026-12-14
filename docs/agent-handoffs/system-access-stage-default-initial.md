# SystemAccess::stageName has a default initializer

Base: main at 53d665a716. Branch `fix/system-access-stage-default`, code commit
1b8a6a7f4d7090511b63d1b1294096f8f0a8c395.

## Problem

bc306be56d added `std::string stageName;` as the last field of `SystemAccess` (`engine/sim/SystemAccess.h`). Tests
that aggregate-initialize `SystemAccess` without that field (`tests/ecs_wave_executor_test.cpp`,
`tests/ecs_guarded_world_test.cpp`, `tests/ecs_cow_parallel_test.cpp`, `tests/ecs_experiments_test.cpp`,
`tests/ecs_wave_replay_test.cpp`) fail every clang build that uses `-Werror`:

```
error: missing field 'stageName' initializer [-Werror,-Wmissing-field-initializers]
```

Seen in Linux CI with clang on main at 7d8b7b3cdd.

## Change

- `engine/sim/SystemAccess.h`: `std::string stageName = {};`. Clang does not report
  `-Wmissing-field-initializers` for a field with a default member initializer, so every existing aggregate
  initialization stays valid. The value is the same empty string as before.
- No test edits.

## Test

The build itself: the ECS test targets above must compile with clang and `-Werror`.

Linux CI (linux-clang and linux-gcc; `ecs_wave_executor_test`, `ecs_guarded_world_test`, `ecs_experiments_test`,
`ecs_wave_replay_test` and ctest): pending. `ecs_cow_parallel_test` is not in that run's target list.

## Not run

- `ecs_cow_parallel_test` with clang.
- Windows, macOS, iOS, Android, web; the Mac quick gate.

## Next step

Linux CI result; review; squash into main.
