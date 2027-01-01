# fledge-actors — stage 10: rules of a match

Owner: engine. Branch `claude/project-thread-otji7q`, goes into `claude/project-thread-85kgdi`, target `6.0.0`. Times: docs/fledge/actors.md.

- `match_config.fdg` reads `rules.actor`; `readConfig` moved from `ActorModule.cpp` to `ActorConfig.cpp`, which gives it the document and takes the
  values. Locomotion, last standing, gear and types of cars keep the readers of their owners: a callback asks for them when their turn comes.
- The fields of a flight on the way to C++ (`engine/sim/fledge/FlightFields.h`) came out of `engine/game/fledge/RulesFields.h`, so that both hosts use them.

Checked on Linux, gcc, Release, with libraries of an earlier build: `tests/fledge/match_config.cpp` gives the digest of the C++.

NOT RUN: a full build and the tests of the merged tree (main port thread), Metal, WebAssembly, MSVC, macOS, iOS, Android, Studio, `check_feature.py`.

Next: the map of a match (`ActorHost::setup`), then what is left of `engine/character/vivid`.
