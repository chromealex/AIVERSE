# Handoff: moving boxes and pairs from the package `spatial`

2026-12-29, landed in `claude/project-thread-85kgdi`: 2aeb858969. Written after the stage, from its commits, `docs/fledge/core.md` and the full test run.

## Done

- `DynamicAabbTree.h`, `IncrementalSap.h` and `SweepAndPrune.h` of `engine/spatial` are deleted; `spatial/moving` and `spatial/sweep` of Fledge do their work.
- The tests `tests/libraries/spatium_pairs_knn.cpp`, `spatium_queries44.cpp` and `spatium_swept_events.cpp` follow.

## Results

- No separate comparison with the old code is recorded for this stage.
- Full run on Linux x64 at 37ee8644ff (whole set: 1514 of 1543 passed). Passed here: `spatium_pairs_knn`.

## Not run, open

- Windows (MSVC), iOS, Android and the web at these commits.

## Next

- The rest of `engine/spatial`: `fledge-core-spatial-search.md`.
