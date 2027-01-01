# fledge-actors — stage 3: what people do in a tick of a match

Owner: engine. Branch `claude/project-thread-otji7q`, goes into `claude/project-thread-85kgdi`, target `6.0.0`. Times: docs/fledge/world.md.

- `match_people.fdg`: shots and what they hit, harm, bags, actions, driving without a type, blades, thrown things, plain bots, rounds with a bomb, the
  end of a match. It works in the rows of the components; no copy of a person is made.
- `ActorPeople.cpp` lends the columns (each person has a row in each of eight columns: a world that was read back can hold them in another order) and
  answers what only the host knows. Its `static_assert`s hold how the fields lie; the constants at the top of `match_people.fdg` are the same.
- Gone: `ActorMelee.cpp`, the systems in `ActorSystems.cpp`, `shoot` and `finishRound` of `ActorModule.cpp`, `hitGrid`.
- Fields of `CharacterInventory`, `CharacterMelee` and a few others changed places; saves write field by field and stay the same.

Checked on Linux, gcc, Release, tree b799ed0eb: `fledge_match_people` (six kinds of matches equal to the C++), `actor`, `actor_transport`, `shared_match`,
the real host replay and all region tests of actors pass: 33 of 33 tests of this area.

NOT RUN: numeric mode float of a whole match, Metal, WebAssembly, MSVC, macOS, iOS, Android, Studio, `check_feature.py`.

Next: errands of bots, people in the air, bodies and cars pushed apart (`people_places.fdg`), then rules, regions and saves of `engine/actor`.
