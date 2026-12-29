# fledge-actors — stage 31: saves of the match of people

Owner: engine. Branch `claude/project-thread-otji7q`, goes into `claude/project-thread-85kgdi`, target `6.0.0`.

- `engine/fledge/game/actor_save.fdg`: `save`, `load`, `sound_world`; see docs/fledge/actors.md, "Saves of a match of people". It has
  `ActorHost::serializeState`, `minimumSaveVersion` (`has_origins`) and `validatePortableWorld` of `ActorModule.cpp`. `load` wants the entities alive already:
  the allocator and the rest of the world are the simulation's.
- `bytes` of people, ways of moving, the last one standing, gear and races now read what they write: flags become 0 or 1, of two entries with one number
  the first counts, a kind that does not exist makes the save broken.

Checked on Linux, fixed point, against the C++ before: more than 200 matches of fifteen kinds, about 1900 saves: the same bytes; each save was read back, and the
match went on tick by tick as in the C++. In each save forty times one byte was changed: both took or refused the same ones, and the state after it and
`validatePortableWorld` were the same, except for three directions of a shot of some millions of metres, which the C++ took because of an overflow and Fledge
refuses. `module_tests.py actor_match` has 23 matches, three with saves.

NOT RUN: numbers with a floating point against the C++ before, saves of an old game as a file, a full configuration and build and the tests of the merged
tree (main port thread), Studio, WebAssembly, MSVC, macOS, iOS, Android, `check_feature.py`.

Next: regions and streaming of the match.
