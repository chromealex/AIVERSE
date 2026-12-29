# Navigation mesh and links beside it in Fledge

- `engine/fledge/game/nav_mesh.fdg` is all of `engine/nav/NavMesh.h`: columns of any source (`Source`: two functions), tiles, refresh, telemetry, paths, routes over
  links, digest. `outside.fdg` had a part of it for the grid only; it now gives the grid as a source.
- `engine/fledge/game/off_mesh_links.fdg` is `engine/nav/OffMeshLinks.h` without the saving of a `LinkTraversal`, which goes with the archive of `engine/mechanics`.
- Compared with the C++ at 71045111d8 by the same random calls: 60 maps with 240 states, 1284 paths, 1287 routes (180 legs over links), 600 sets of links with 5907
  steps. Sums in `game/nav_trials.fdg` are equal, in fixed numbers and in floating ones (`fledge test --feature float`).
- No C++ sides: both files wait for their callers, `docs/fledge/core.md`.
- Not run here: the generated C of the game library and its matches; a match uses the changed `outside.fdg`.
- Next: `OrcaGpuBatch.h`, `GpuOrca.h` with the compute profiler.
