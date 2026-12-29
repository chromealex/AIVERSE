# fledge-world — stage 5: cities, planets, caves, fields over a map

Owner: engine. Branch `claude/project-thread-1rl4ex`, goes into `claude/project-thread-85kgdi`, target `6.0.0`. Parts and times: docs/fledge/world.md.

- In Fledge now: what fills maps from a seed (`map_fill.fdg`, `map_join.fdg`, `city_plan.fdg`, `city_fill.fdg`, `planet_land.fdg`, `planet_fill.fdg`), the
  cube sphere (`cube_sphere.fdg`), caves: their field, index of changes, walls, seams between blocks, holes, shafts, rims, bodies and charts
  (`cave_*.fdg`), and the fields over a map: fire, water, mud, creep, heat (`map_fields.fdg`). The C++ of these is deleted; the headers hold the types,
  check the settings and call `engine/fledge/Caves.h`, `CaveSeams.h`, `CaveHoles.h`, `CaveBodies.h`, `MapMake.h`, `MapFields.h`.
- Cities: the C++ gave other cities with GCC than with Clang. Now every build gives the cities of Clang.
- `CubeSphere` of `engine/world` stays next to `cube_sphere.fdg` as long as its users ask for one place at a time from C++.

Results (Linux container, x64, GCC), on the merge with the shared branch:

- Old against new: the digests of `tests/fledge/caves.cpp`, `cave_seams.cpp`, `cave_holes.cpp`, `map_make.cpp`, `map_fill.cpp`, `map_fields.cpp` are those of the C++.
- Build of 903 steps with `nemi_tests`, `nemi_game_view` and the tests of caves: no error, after one library was added to the link of `cave_holes`.
- 35 test programs of caves, SPATIUM and planets: all passed.
- `nemi_tests`: `gen_` 388 checks, `city_` 231493, `grid_fields` 28, `vision_` 30, `traffic` 31774, `road` 201: 0 failed.

NOT RUN: the whole suite, Metal, WebAssembly, MSVC, macOS, iOS, Android, a graphics card, `check_feature.py`.

Next: what units see, streets for traffic, cells of a map, shapes of faces (written and compared, not in the tree yet); then the rest of the
characters, buildings, the logic of games.
