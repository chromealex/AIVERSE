# fledge-actors — stage 13: the map of a match and saved matches

Owner: engine. Branch `claude/project-thread-otji7q`, goes into `claude/project-thread-85kgdi`, target `6.0.0`. Times: docs/fledge/actors.md.

- `match_map.fdg` reads and checks all parts of a map of people in the order of `ActorHost::setup`; the host adds what it is told (`ActorMap.h`).
  `OrientedBox.h` is gone: the triangles of a turned box are made there. `ActorHost::lootOf` is the one place that loads weapons that lie about.
- `match_saved.fdg` checks a match from its components or from a save; the two C++ lists of rules are one.
- Still C++: handles of entities, gear, gait and race checks of their own areas, the order of bytes of a save.

Checked on Linux, gcc: `tests/fledge/match_map.cpp` gives the digests of the C++ before; `actor`, `shared_match` and `ecs_real_host_replay` pass with the new objects.
A solid with the id 4294967295 now comes first in `SpatialWorld::colliders()` and came last before (area core, nothing depends on it here).

NOT RUN: a full build and the tests of the merged tree (main port thread), Metal, WebAssembly, MSVC, macOS, iOS, Android, `check_feature.py`.

Next: seats of cars and the rest of `engine/actor`, then the GPU passes of `engine/character/vivid`.
