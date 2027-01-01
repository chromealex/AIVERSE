# Fledge, core: shape of road networks

`road_net.fdg` builds what `buildRoadGeometry` and `rasterizeRoads` built in C++. `road_rows.fdg` reads a network from a row of numbers and
writes the shape as one. `engine/fledge/RoadNet.h` has both for `Fixed` and `FloatReal`. `engine/roads/RoadNet.cpp` went from 756 lines to 348:
it writes and reads the rows and keeps small helpers (`roadSampleAt`, `roadProject`, `roadStripPolygons`, `roadFillPolygon`, `roadDecks`) until their
callers are Fledge.

- `rasterizeRoads` no longer takes the geometry: it makes its own on flat ground.
- The C++ meant to shorten worn stretches in front of a bridge, but the list of bridges was still empty at that point. The result is kept: worn
  stretches are not shortened there.

Checks, old C++ against Fledge on Linux x64: 9500 random networks in the exact mode (5 million points, 35 758 junctions) and 3000 in the float mode, no
number differs, covered cells the same. Time in the exact mode: 14.9 s before, 14.2 s now for 2000 networks. `tests/fledge/road_net.cpp` has one digest
for the old C++, x64 and WebAssembly.

Two older tests looked for text of the shaders from before the port: `terrain_staged_compile_rejection_with_log_is_not_rebuilt_each_frame` and
the fallback of `tests/render/HdrShaders.h`. They ask `terrainProgram` now.

`transport_udp_survives_packet_loss` fails on a machine without IPv6: the second half of it connects to `::1`.

NOT RUN: Studio and a client with roads, GPU backends, MSVC, macOS, iOS, Android, the whole suite.

Next: the meshes of roads (`RoadView.cpp`).
