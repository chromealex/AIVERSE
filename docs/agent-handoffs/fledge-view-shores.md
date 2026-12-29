# fledge-view, stage 19: shores and water of a map

Owner: view, fx, ui. Branch `claude/project-thread-fwc56w`, into the port branch, target `6.0.0`.

- `engine/fledge/view_shores.fdg`, `view_shore_mesh.fdg`, `tile_noise.fdg`, exports in `exports/view_shores.fdg`; the C++ side is `ViewShores.cpp`.
- `GameWater.cpp` keeps the types and their JSON, `GameShoreView.cpp` the materials, models, uploads and the exchange of prepared shores.
- `road_paint.fdg` takes its noise from `tile_noise.fdg`; its pictures did not change.
- Compared with the old C++: banks, water, cliffs, shores, triangles, pictures and single heights on 300 random maps, no difference.

Not run at this commit: the full build and its tests, Metal, a phone. Measurements: docs/fledge/view.md.

Next: descriptions of shores, looks and planets (JSON) in Fledge; plants on planets.
