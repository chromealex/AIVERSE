# GameCore match document and authored entity placement

Implementation b80247f776.

Continues the simulation changes after cd4d6ac043. Last migration reading 31.3% switched, 57.7% written.

## Native comparison

`engine/game/GameCore.cpp::setup` refuses a world with a bodies array alongside actor or voxel systems before invoking the generator. It delivers the final JSON to the AI loader and retains the map for project modules. `GameCore.h` exposes matchMap, mapData, generatedMap and mapPlaced. The placement resource retains authored indices, including a null entity for each static collider, without entering the hash or archive.

Two regressions were reproduced before the change.

- `match_setup` checked for planet arrays only when a generator was requested. Even an empty bodies array entered the hosted setup hook. The fixture failed with “unexpected host setup”. The check now runs independently of generator selection. A hosted world without a bodies array still follows its existing route.
- The generator preserves arbitrary project keys using `map_request.as_is`. Those nodes carry raw JSON in a numeric token, suitable for serialization. A project reading an object directly saw the wrong node type and the second fixture failed. The map is now decoded from that serialized result before controller selection and project installation.

`game_core.match_map` returns the immutable JSON string that was used to build the match document. `map_data` decodes a fresh tree for callers that inspect or modify fields. `generated_map` returns the optional changed document. `map_placed` returns a copy of the value-type entity list. This stays with the match through rewind and load, outside the mutable snapshot payload. The default unconfigured game has null map data and no placements. Generation detection compares the emitted compact map with the compact input. Existing generators replace the generation request with generated data. The implementation does not attempt structural equality for arbitrary external JSON rewrites.

## Checks

A first staged run encountered a concurrent tables change with unsupported bool map keys. After the owning agent changed those keys to FlagKey, the pinned interpreter passed 25/25 fixed and 25/25 float across core_map, project_ai, headless_generate, shared_actor and headless_actor. Compared the staged source files and test with the worktree. The new cases cover early refusal, generated object and array types, read isolation, static collider holes, eager rewind and save transfer to a fresh setup. No executable or native binary was rebuilt. No generated sources, bridge, CMake files or Ready entries changed.
