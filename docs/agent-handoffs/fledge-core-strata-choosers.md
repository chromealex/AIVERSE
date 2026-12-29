# Handoff: STRATA: views, sources, the choice on the card, its trials and Metal draws

2026-12-29, landed in `claude/project-thread-85kgdi` in the commit that brings this file. Before it: `fledge-core-strata-modules.md`.

## Done

- `strata_view.fdg`: the choice on the processor, the picture of clusters for debugging, the summary of depths.
- `strata_source.fdg`: models on the card, candidates for the renderer, commands, the preview, what the card needs for its own draws.
- `strata_chooser.fdg`: the choice on the card alone, with the tree over instances or with one mask for a group; reads and their checks.
- `strata_trials.fdg`: the proof that the tree chooses the same, times of both ways, trials for groups.
- `strata_icb.fdg` and the kernel `encode` in `engine/compute/shaders/strata_select.fdg`: draws that the card encodes itself on Metal. The kernel replaces
  the Metal text of `StrataMetalIcbArguments.h`.
- `strata_casters.fdg` (second commit): the clusters of one part, seen from everywhere, as what stops traced light, for `gi_movers.fdg`.
- None of it is connected: it waits for the renderer in Fledge (Ready list in `docs/fledge/core.md`).

## Results

- The same random program was run with the C++ and with Fledge on a device that notes every call (`tests/fledge/trace_device.h`): 400 random models with 90
  steps each gave the same sums and the same calls. So did 200 models with 0.5, 4 and 10 % of the calls refused. Proofs (none, waits, same, different, refused,
  expired), trials (refused, waits, polled, tried, no room), the tree, groups, probes and Metal draws all happened.
- `strata_casters.fdg` was added to the same program afterwards: 60 models (78 choices made, 243 refused), also with 0.5 and 4 % of the calls refused: equal.
- One difference is wanted: after a refused read the C++ asked for the next one and threw its answer away, Fledge does not. For the runs with refused
  calls the C++ was changed in this point.
- `tests/fledge/modules/strata_choice_test.fdg` holds two sums, and fails if one of these outcomes does not happen any more.
- `tests/fledge/kernels/strata_commands.fdg`: 22 cases of `encode`. The recorded runs were also given to the old Metal text, compiled as C++: equal.
- `pretended_gpu` can answer reads and times (`ANSWERS`), and sums the contents of uniforms instead of their address.

## Not run, open

- Any graphics card, Metal above all. The recorded runs of `encode` have not been repeated on a GPU.
- That a measured way is preferred: it depends on the time of the processor, so the comparison never saw it. Its rule is tested in `route_costs.fdg`.
- Trials that the budget shared by the whole card refuses did not happen in the comparison.
- `strata_casters.fdg` does not check the vertices of the model against the bytes that it was uploaded with, as the C++ did: models in Fledge do not
  keep that number. It does check that they lie inside of the shared buffer.
- A full build with these modules.

## Next

- The renderer in Fledge calls these modules; then the C++ goes.
- `GeometryScene*` and `prepareStrataOnlySource` of `StrataModelAdapter.cpp` belong to the render thread.
