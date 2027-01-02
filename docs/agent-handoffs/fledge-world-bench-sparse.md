# Sparse ground in headless path benchmarks

Implementation 5da652cfc3.

Base `0518516ddd`. Shared progress 31.3% switched and 57.5% written.

## Native comparison

`apps/headless/main.cpp::benchPaths` samples pairs until it obtains all
requested queries on flat maps. The 1,000 attempts per query apply to
planets and to benchNav. The local tile comparison has its own 200
attempts and skips direct lines. In `engine/fledge/game/headless_bench.fdg`
the common flat sampler now takes the appropriate limit for each caller.
After 1,000 misses in the unlimited case it checks the ground once, using
the same passability function without advancing the generator. This keeps
the existing safe failure for a completely blocked flat map. Extremely
sparse but valid maps can take a long time, as in C++.

Reviewed benchGroup selection, start cells, move command, arrival and
histogram sampling, flow peaks and profile against the native loop.
No changes to group movement, nav solvers, planetary samples or clocks.
The existing guard for a missing surface or empty planet sample remains.

## Checks

Independently evaluated the PCG32 recurrence in `engine/core/Random.h`
using seed 7 and four draws per attempt for an 8 by 8 map with only cells
28 and 29 open. Attempts 1287 and 3032 give (29,28) and (29,29).
The previous path sampler returned status 1 instead of 0 on the first
request. The existing navigation limit correctly yielded zero queries.

Pinned interpreter, fixed and float separately:

* `tests/fledge/modules/headless_bench_sparse_test.fdg` passed 3/3 in
  each mode, including all four path passes, the two ordered pairs, the
  ending RNG state, empty nav and fully blocked ground.
* `tests/fledge/modules/headless_bench_test.fdg` passed 5/5 in each mode
  against the earlier native fixtures, including fixed group checksums.

No native rebuild or timing comparison. Next check a compiled sparse
map invocation with the same seed and verify the non-timing columns.
