# Fledge, core: pictures and shapes of roads, angles of the simulation

`engine/roads/RoadKit.cpp` keeps the list of materials and turns the answers of `engine/fledge/RoadPaint.h` into images and triangles. The
rest is `road_paint.fdg` and `road_shapes.fdg`. `real.fdg` got the angles of `engine/core/FixedMath.h` and conversions.

Checks, old C++ against Fledge on Linux x64:

- 11 tiles of 256 x 256, both atlases, 143 carriageways of random road types (45 MB): every byte the same.
- 11 shapes in 3 sizes: the same triangles, corners at most 6e-8 apart.
- `tests/fledge/road_paint.cpp`: one digest from the old C++, the new code on x64 and in WebAssembly.
- `tests/fledge/turns.cpp`: 340001 pairs of numbers, 6 functions, both numeric modes, every bit the same.

NOT RUN: Studio and a client with roads, GPU backends, MSVC, macOS, iOS, Android, the whole suite.

Next: the geometry of roads (`RoadNet.cpp`), then their meshes (`RoadView.cpp`).
