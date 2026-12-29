# Handoff: archives of other formats, buildings as glTF files

2026-12-29, landed in `claude/project-thread-85kgdi`: b8fb2ebed3, 7587c2a82d. Written after the stage, from its commits, `docs/fledge/core.md` and the full test run.

## Done

- `tools/nemibuild/fledge/unpackers.fdg` replaces `engine/pack/Unpacker.*`: manifests, which unpacker reads a file, runs of its program, files of a folder without links.
- `glb_out.fdg` replaces `BuildingGlbWriter.h`.

## Results

- Tests: `tests/fledge/unpackers.cpp`, `tests/fledge/glb_out.cpp`.
- Full run on Linux x64 at 37ee8644ff (whole set: 1514 of 1543 passed). Passed here: `fledge_glb_out`, `fledge_unpackers`, `library_bridge_generator`, `library_building_style`.

## Not run, open

- Windows (MSVC), iOS, Android and the web at these commits.

## Next

- The C++ sides go when their last caller in C++ has moved.
