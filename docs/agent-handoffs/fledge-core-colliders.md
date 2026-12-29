# Handoff: colliders of a world

2026-12-29, landed in `claude/project-thread-85kgdi`: 1eed0f19b6, 5307317c09. Written after the stage, from its commits, `docs/fledge/core.md` and the full test run.

## Done

- `world_solids.fdg` is an object with a memory of its own behind `SpatialWorld`; the C++ of the grid, the casts and the triangles is gone.
- The compiler is the joined one of the branch `claude/engine-next` since this stage; `generate.py` makes the libraries side by side.

## Results

- Times for 20, 2,000 and 50,000 solids: the table "Colliders of a world" in `docs/fledge/core.md`. Large worlds are faster, small ones, copies and loops right after a change slower.
- Full run on Linux x64 at 37ee8644ff (whole set: 1514 of 1543 passed). Passed here: `fledge_world_solids`.

## Not run, open

- Windows (MSVC), iOS, Android and the web at these commits.

## Next

- Speed up the slower places after the move, before 6.0.0.
