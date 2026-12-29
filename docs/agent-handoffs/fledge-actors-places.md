# fledge-actors — stage 4: errands, people in the air, bodies and cars pushed apart

Owner: engine. Branch `claude/project-thread-otji7q`, goes into `claude/project-thread-85kgdi`, target `6.0.0`. Times: docs/fledge/world.md.

- `people_places.fdg`: which thing a bot goes for, stairs of a house, a place in the ring and the turn to it, keys and the way home in the air, the
  ground below, the free side of a building put on somebody, people pushed out of units, cars that meet, the nearest helper.
- `ActorBots.cpp`, `ActorGridBodies.cpp`, `ActorLastStanding.cpp`, `ActorVehicles.cpp` gather the facts from the world and call it.
- `tests/fledge/match_people.cpp` has five more kinds of matches here: a crowd with units, last standing with bots that nobody commands, the same
  with `bots` rules, houses with such bots, buildings that are put on people. Each function was seen to be called in them.

RESULTS

NOT RUN: numeric mode float of a whole match, Metal, WebAssembly, MSVC, macOS, iOS, Android, Studio, `check_feature.py`.
