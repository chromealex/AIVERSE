# A world of entities in Fledge, and the bytes of a save

Branch `claude/project-thread-1rl4ex`, in `claude/project-thread-85kgdi` since 2ad55b4cc and f790adf65.

- `engine/fledge/ecs_world.fdg`: entities with generations, rows of components in the order of the C++ pools, removal that moves the last row,
  copies of a world that share pages. An entity that goes takes its components along. How to write systems on it: "A world in Fledge" in
  `docs/fledge-in-engine.md`.
- `engine/fledge/archive.fdg`: the bytes of `engine/core/Archive.h`; one function writes and reads. Its test holds bytes that the C++ gave.

Checked: `fledge test` of both files, Linux container, x64. No C++ calls them; the C++ stays until its callers have moved.
NOT RUN: float mode, other platforms, Studio tests.

Next: saves, checksums and the match itself (`fledge-world-saves.md`).
