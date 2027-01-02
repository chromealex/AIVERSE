# CPU map generation for standalone hosts

Implementation 8d1477507a.

The pre-stage progress report lists 301 lines in engine/game/gen. The latest whole-engine reading was 31.3% switched and 57.8% written. MapGen.cpp already appears in the clients Ready list.

## Comparison

The MapGen.h API has two generation paths. Match startup uses the existing map_maker.apply with the simulation's seat count. The direct generateMap API accepts a request independently of the template and optional terrain material IDs from game.json. The latter was missing from the standalone host. The new match_setup.generate_map accepts the rules, template, request and visual terrain as JSON nodes, a match seed and a default player count. Supply data.nothing() for absent visual data.

Both paths use game/map_made.fdg for the terrain, navigation and planet callbacks in MapGen.cpp. Its rules projection now marks all placeOn foundations in one pass as in Facts. The previous projection scanned every unit type once for each type. Both paths use the same generator. The direct path decodes its result so callers can inspect preserved project metadata and packed rows as JSON values.

The existing map_request handles presets, parameters, request parsing and exact seed literals including decimal fallback. game/battle_map prepares external templates, player slots and visual layer IDs. hashes.fnv64 over compact game_data.write is the map hash. map_ground now returns the symmetry sector with a folded cell and supplies the clamped cell and corner transformations to map_join and bulk folding. Grid storage uses an extra row and column of corners. The integer noise functions, SplitMix64, square root and eight-neighbour distances already had Fledge implementations.

## Checks

The pinned interpreter fetched locked dependencies in a separate build directory. map_generation_test, headless_generate_test and core_map_test passed 15/15 fixed and 15/15 float. The new module checks the C++ cases in tests/tests_view.cpp against tests/UnitTests.h. All eight fixed-point map hashes for classic, continents, islands, highlands, canyons, lanes, caves and metal matched. The generated planet hash also matched. Float checks structure, explicit seed reproducibility, and the same integer noise sample hash b63f6f508d85105f. All 8000 symmetric cell centres round-trip. Other checks cover invalid presets, user overrides, independent visual layers, large seeds, template preparation and water distances.

The initial planet test read a compact array token before decoding it. Decoding the generated JSON as GameCore does fixed the check. No golden changed. This stage used the checked-in C++ references and did not rebuild the native test binary.

## Scope

Seven CPU files accounting for 198 lines were added to Ready in world.md. GpuGen.h accounts for the remaining 103 lines. It still owns device validation, buffer dispatch and shutdown for previews. The CPU generator never calls those wrappers during match setup. No sources were removed. Keep the GPU wrapper until its callers and device lifecycle have been ported.
