# Fallible ECS snapshot capture

Base `89e47e5f4a`, registration `1d53a9787f`, implementation `9779e90b80`.
The last team progress measurement was 31.4% switched and 59.3% including Ready.

In `engine/core/ECS.h`, Pool::kept constructs all missing pages before publishing the replacement.
World copy shares whole packed pools and COW resources. Deep snapshots invoke resource constructors.
In `engine/fledge/ecs_registry.fdg`, keep and copy_from now propagate constructor errors.
Capture prepares checked copies of dirty rows and deep singleton values across the entire registry.
Only then can ecs_world publish pages and the registry replace the destination or take new references.
This also protects an earlier column and a pre-existing destination on failure, beyond the per-pool
guarantee measured in C++. Constructors must treat input as read-only. Unchecked value copies and
restoration still use the ordinary clone callback. No new bridge or native game dependency.

## Checks

Built `tests/fledge/compare/old_sums/ecs_capture.cpp` with Clang C++20 -O2 and
NEMI_NUMERIC_FLOAT set separately to 0 and 1. Both executions printed identical values.

- `257 1 0 0 256 512` on second-page failure, one page still shared and the previous rows intact.
- `512 1256 0 3` on retry and immediately repeated snapshot, two pages copied then none.
- `7 8 8 0 1` for deep resource failure, recovery and sharing under COW.

Ran the small staged modules in both fixed and float. Fledge test and --interpret passed
ecs_capture 9/9, ecs_packed 16/16, ecs_cow 14/14, ecs_copy 10/10 and ecs_audit 8/8 per run.
Fledge test also passed ecs_registry 11/11 and ecs_journal 9/9 per mode. Totals include imports.
An initial parser error from an inline increment was corrected. An earlier packed test counted
staged copies as ordinary unpack operations. It now independently checks 257 initial copies,
256 successful preparations before the failure and 257 actual unpacked rows.

## Boundary

Keep ECS.h out of Ready. The C++ owner-thread audit check and concurrency of direct captures
still need separate evidence. Only registered constructor errors are recoverable here.
No full build or landing was attempted. Next verify owner-thread filtering and integration.
