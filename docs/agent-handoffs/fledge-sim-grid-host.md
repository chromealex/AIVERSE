# Map grid and field hosts

Implementation c63fab7f60.

Branch `codex/nemi-dec29-port`, starting revision `e4fbcc7f37`.
Last tracker 31.3% switched and 56.4% written before adding Ready entries.

## Source comparison

- `engine/game/MapGrid.cpp` maps to `game/map_grid.fdg` for initialization,
  character flags, height samples, gradients, clearance, occupancy, step
  masks, build and line checks, road graph, spatial buckets, grid, mesh
  and hybrid routes, and single, batch and incremental jobs. It uses
  map_cells, map_ways, map_grid_sphere and map_hpa. The Fledge batch
  scheduler uses independent searches assigned by lane and runs fewer
  than four jobs locally. Results are collected in request order.
  `game/battle_map.fdg` loads assets before match setup and
  `game/ground_setup.fdg` validates and decodes int16 corner blobs.
  The encoder now fills one byte array with masked little-endian words.
  Previously the high byte of a negative corner reached chr as a negative
  value, and each byte replacement copied the whole string. The body
  loader now follows applyCornersFile's array guard.
- `engine/game/GridFields.cpp` maps to `game/grid_field_setup.fdg` for
  initial layers, emitters, fuel masks and flow heights, and
  `game/grid_fields.fdg` for hooks, spread, layer and cell conversion,
  writes and crossings, movement, speed, vision, reveal, counts, hashes
  and archives. The match installs gridfields through match_run. Kernels
  and changes use map_fields. No movement or navigation policy changed.
- `engine/game/GridFieldData.cpp` maps to the raw and to_fixed functions
  in `game/outside.fdg`, map overrides in rules_fields, RLE in map_fields
  and layered initialization in field_start. Layer keys use the signed
  decimal prefix and narrow after strtol saturation. The former helper
  capped the magnitude at 2^31 before conversion. On 64-bit macOS
  `4294967297suffix` selects layer 1. Saturation follows the target's
  C long width. Only the macOS arm64 path ran here.

These source files are ready for their callers to move. The native
build still uses them. No C++, generated files or build rules changed.

## Checks

The initial filtered interpreter run failed both signed-corner tests and
the wide layer test. The complete `tests/fledge/modules/grid_host_test.fdg`
then passed 6/6 in fixed and 6/6 in float. It also checks body selection,
a map edge shared by three field layers, a falling threshold, reveal and
unblocking, archive restore and incremental versus synchronous pathfinding
before and after removing a wall.

Independent expected values were derived in memory from GridFields.cpp
and HashPrimitives.h. The chunk contains 26 int32 zeros then 20. The
outer FNV-1a hashes field count 1, the uint64 chunk digest, crossing
count 1 and four words (0,2,8,20), giving 12577225128115536111.
The archive uses the 32-bit words (1,27,26,0,1,20,9,9,0,1) followed
by that crossing as u16, u8, i32, i32. Its 51 bytes hash to
15233009862222722989. No expected values came from the Fledge run.

Next run the full module suite and the existing native map_fields
and map_grid comparisons after the quiet window. No native build or
full suite ran here.
