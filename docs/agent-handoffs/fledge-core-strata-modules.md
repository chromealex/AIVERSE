# Handoff: STRATA: models, files, disk, memory and drawing

2026-12-29, landed in `claude/project-thread-85kgdi`: 8714e0b73a, cb0304c046, 47871f1a50, 99fc59780f. Written after the stage, from its commits and `docs/fledge/core.md`.

## Done

- `strata_model.fdg`, `strata_costs.fdg`: models, their files, the choice of a way.
- `strata_disk.fdg`, `strata_pages.fdg`: pages of clusters from files. `strata_memory.fdg`: clusters in the memory of the card.
- `strata_drawn.fdg`, `strata_views.fdg`, `strata_leaves.fdg`, `geometry_pool.fdg`: models drawn in clusters, buffers that models share.
- `tests/fledge/modules/pretended_gpu.fdg`: a device for tests of modules that draws nothing.
- None of it is connected: it waits for the renderer in Fledge (Ready list in `docs/fledge/core.md`).

## Results

- Drawing, views and the shared buffers were run beside the C++ on a device that notes every call: 500 random models, with refused calls and with memory that is used again, gave the same sums and the same calls.
- Models, files, pages, costs and memory were compared with the C++ the same way and gave the same sums.
- `tests/fledge/modules/strata_memory_test.fdg` and `strata_drawn_test.fdg` hold the sums.
- The last full run of all tests (37ee8644ff) is older than these commits.

## Not run, open

- The new modules on any graphics card.
- A full build with them.

## Next

- Views, sources and the choice of clusters with its trials and Metal draws (`strata_view`, `strata_source`, `strata_chooser`, `strata_trials`, `strata_icb`): written, being compared with the C++.
- `GeometryScene*` and `prepareStrataOnlySource` belong to the render thread.
