# Handoff: pictures beside the picture of the opaque pass, in Fledge

2026-12-29, branch `claude/project-thread-85kgdi`, in the commit that brings this file.

## Done

- `engine/fledge/surface_targets.fdg`: `Renderer3DSurfaces.h/.cpp` without the rows of motion. Textures for normals and roughness, the two of mirrored light, the light without a direction, the
  result of the shade in corners; the pass with several targets, with fewer when the card refuses some; the second pass that draws the kept draws again; what happens when a program fails.
- `engine/fledge/moved_things.fdg`: `prepareAoMotionRows`. A row for each solid part: where it was in the picture before, a name of its surface that is never given twice, how a part that bends stood.
- The renderer gives what only it can do as functions (`surface_targets.Hands`): numbers of the frame, drawing items of the queue, handing pictures to the effects.
- Not connected: `docs/fledge/core.md`, "Ready, waits for its callers". The caller will be the frame of the renderer. `MotionFrame.h` stays, `Renderer3DMotion` uses it.

## Results

- 20,000 random views, 140,000 pictures: the old C++ and Fledge gave the same calls of the device and the same numbers. All reasons to refuse were met. Old 2.27 s, Fledge 2.72 s,
  with the writing down of calls in both. Only the sign of zeros in the way back of a rigid part can differ (`-0` or `0`), found once in 21,000 pictures.
- `tools/fledge/module_tests.py surface_targets` passes (600 views, recorded sums).
- To compare again: `tests/fledge/compare/core/run.sh surfaces 0 3000`; the water of the stage before with `water`.

## Not run

- The whole engine, a real graphics card, GCC against Clang.

## Next

- The parts of the renderer that use it: `Renderer3DModelPass`, `MainOpaque` and the frame itself (see `fledge-port-for-codex-2026-12-29.md`).
