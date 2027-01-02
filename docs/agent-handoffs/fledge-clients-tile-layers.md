# Tile layers in headless and client views

Implementation 9ea6f33c26.

Base `7a99801999`. Before landing, 31.3% switched and 56.4% written.

Checked `engine/game/Tiles.cpp` and `Tiles.h` against the existing compact table in `tile_maps.fdg`. Hashing, blob indices, weights, adjacency, fixed cells, letters and baking still use that table. The name and character lookups remain in `game/tiles.fdg`. The new `game/tile_layers.fdg` expands the terrain view on request, preserves signed seed bits as unsigned JSON, orders fixed overrides by cell and returns empty tiles for an entire partially invalid rectangle.

Both forms of map application live in `game/battle_map.fdg`. The file form still resolves corner files and generation first. Headless now validates the seed even when only terrain is needed. Object members no longer leak into the fields array. Fractional size and seed values use the active Real format before truncation, following Json::integer.

The interpreter passed 4/4 fixed and 4/4 float with filter `tile layer` in `tests/fledge/modules/tile_layers_test.fdg`. Checked unknown and missing cells, clipped overrides, fixed and automatic atlas selection, round trip, idempotent level and resource application, invalid seeds and field shapes. Compared by source with the C++ wrapper and its game data contract. No native build or generated edits. Next run the native `tests/fledge/tile_maps.cpp` harness when native checks resume. Keep C++ until the editor and display callers switch.
