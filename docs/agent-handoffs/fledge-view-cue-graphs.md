# fledge-view, stage 13: graphs of cues and files of emitters

Owner: view, fx, ui. Branch `claude/project-thread-fwc56w`, into the port branch, target `6.0.0`.

- `engine/fledge/cue_graph.fdg`, `emitter_files.fdg`, `asset_fields.fdg` (fields of strict files, on the rows of `game_rows.fdg`).
- `engine/fx/SpectraFxFiles.cpp` is the C++ side; the headers keep structs and declarations. Texts of files go to Fledge as they are, without `Json`.
- `fog_look.fdg` takes rows too, instead of a text.
- Checks of ranges that C++ still has beside those of `emitter_files.fdg`, until their owners move: `validAppearance` (SpectraFxGpuBillboardRenderer.h),
  `configureState` (SpectraFxGpuSpawnScheduler.h), `SpectraFxGpuLodSettings`. `share_at` waits for the last one.
- The queues around the graphs (inbox, bridge, schedulers) hold state and call the particles. They go as objects, after Fledge 103.

Not run at this commit: the full build and its tests, Metal, a phone. Measurements: docs/fledge/view.md.

Next: function libraries of graphs and what decides whether a graph runs on the GPU; then the queues.
