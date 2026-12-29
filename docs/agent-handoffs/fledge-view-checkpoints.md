# fledge-view, stage 11: files with the state of particles

Owner: view, fx, ui. Branch `claude/project-thread-fwc56w`, into the port branch, target `6.0.0`.

- `engine/fledge/checkpoint_files.fdg`: SPFX, SPFR, SPFT, the report without private numbers and its archive. `byte_words.fdg`: words in the bytes of
  a file; `volume_files.fdg` uses it too.
- C++ shell: `engine/fledge/CheckpointFiles.cpp`. The headers hold structs and declarations.
- `engine/fx/SpectraTimelineCheckpoint.h` is gone: it was a second copy of `SpectraCheckpointTimelineFile.h`, with the same names, and nothing included it.
- Still C++: `SpectraCheckpointFileIO.h` (reads and writes the file; goes to std `fs` with `SpectraSdfFileIO.h`), and
  `SpectraAdaptiveCheckpoint.h`, `SpectraCheckpointReadbackBudget.h` (go with the GPU particles).

Differences and measurements: docs/fledge/view.md.

Next: queues of cues, graphs of emitters.
