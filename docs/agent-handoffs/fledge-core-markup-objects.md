# What MARKUP keeps between calls, in Fledge

Branch `claude/project-thread-mg3t7w`, lands in `claude/project-thread-85kgdi`. The rules of `engine/markup` were in Fledge before; now its classes are too.

- `engine/fledge/markup_board.fdg`: marks, notes and the comment of one frame, what is hidden before anything leaves the device.
- `engine/fledge/markup_clip.fdg`: pictures of the last seconds, which tick a frame showed, what a clip costs.
- `engine/fledge/markup_edits.fdg`: the text of a change of a thing, the history of changes.
- `engine/fledge/markup_facts.fdg`: boxes of the interface, effects that ran, times of a frame.
- `engine/fledge/markup_reads.fdg`: owners of pixels and masks read back from the GPU by ticket, on a `gpu.Gpu`.
- No new functions for C++. The old files stay until their callers are Fledge, see `docs/fledge/core.md`, "Ready, waits for its callers".
- Checked beside the old C++ in one program with the same random calls (`TraceDevice` for the reads, with refused reads, late answers, wrong sizes and
  formats): 36,000 rounds, 21.4 million steps, 0 differ.
- Still C++ only: `MarkupCauses.h` and `MarkupRepro.h` where they take a `Simulation` or its trace; their texts are in `markup_story.fdg`.
- Not run: `nemi_tests`, a real device, a real frame, speed.
- Next: the caches of buildings, the input and window of MARKUP in `apps/client`.
