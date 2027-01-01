# Route packets, match queries and diplomacy

Implementation 76fc828909.

Base `ceafb5671f`. Before integration, 31.3% switched and 57.1% written.

## Source comparison

- `engine/game/RoutesData.cpp` packs endpoints, points, eight offsets per row, zones, slowdown, alternate lines, blockers, tower coverage and the flight flag. `game/routes_data.fdg` now calls the same `packet` and `routes_data` code as the exports. The geometry conversion leaves out blockers and coverage, so the complete conversion restores both. Match setup shares the conversion from an authored route. The existing generic module handles rule loading, JSON, line generation, length, AI distance, flight, screens and screen groups.
- `engine/game/Lanes.cpp` accepts either endpoint order. `game/lanes.fdg` uses the original lane index to break equal absolute offsets, matching stable sort even if the underlying sort changes.
- `engine/game/GameQueries.h` maps its nullable rules reference to `g.core.rules`. `game/game_core.fdg` supplies triggers, modes, hostility, map levels and heights, requirements and costs. Ability queries live in `mech_economy`, `skill_objects`, `skills` and `dungeon`. As in `SkillObjects.cpp`, a negative index has no slot and still allows a global silence. Definition lookup requires a valid index. Territory counts use `dungeon`. Connections, sending, distances and screen queries use `lanes` and `routes`.
- `engine/game/StrategicDiplomacy.h` and its implementation delegate to the same `campaign_treaties.fdg` used by `campaign.fdg` for reading, saving, views, known resources, unknown trades, machine players, protection, passage, requests and advances. The local C++ integer and key validators correspond to `_whole` and `_names`.

## Verification

The pinned interpreter passed `check` and the three tests in `tests/fledge/modules/route_queries_test.fdg` in both numeric modes with the filter `route queries` (3/3 fixed and 3/3 float). The packet test checks every word in both directions and after JSON reimport. The live match test covers screen boundaries, sending, distance, a negative ability index and lane ordering. The diplomacy test exercises invalid fields, duplicates and integer limits. The first map fixture expected an untrimmed length with default trimming. Explicit zero trim and smoothing isolate the length query.

No native rebuild or generated changes. Next run the complete module suite and shared match regeneration checks before retiring any C++ caller.
