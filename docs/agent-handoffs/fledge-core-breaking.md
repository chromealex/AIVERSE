# Fledge, core: meshes that break and are cut

The cutting comes from the package `geometry` of Fledge (`geometry/mesh`). `engine/fledge/breaking.fdg` adds what the engine needs: corners with colors,
tangents and joints, sites around a blow, the look of the new sides, mass, neighbours. `engine/fledge/Breaking.h` is the C++ side.

- Deleted: `engine/geometry/fracture` and `tests/libraries/mesh_fracture_tests.cpp`. The build target `NEMI::lib_mesh_fracture` stays and links `nemi_fledge`.
- The demo `demos/anatomy-fps-spas` uses the new header. It did not compile before this stage either: a header had moved to `engine/destruction`.
- Still to bring back, by way of the package `geometry`: boxes that are turned to fit, convex hulls and convex parts of a piece (now in
  `engine/spatial`), more than 50 joints in one mesh, and a texture of 0 to 1 over a new side.
- Pieces are not the same as before for the same seed: the package draws its numbers and cuts its lids its own way.

Checks on Linux x64: `fledge test breaking.fdg` 11 of 11, CTest `fledge_breaking`, `library_anatomy_damage`, and the demo with
`--smoke --smoke-scenario prop-mesh-split` on lavapipe: PASS, 11 shards, new sides, 10 pieces of debris. `--smoke` alone was run only with `--target wall`,
where it has nothing to hit. Not run: macOS, Windows, web, the rest of the scenarios.

Time against the old C++, best of 60, with the package of fledge PR 78 (ab4be56e; the pins of `engine/fledge/fledge.toml` still name an older one, which
takes about 1.5 times as long to break a mesh):

| | C++, ms | Fledge, ms |
|---|---|---|
| Cut 5120 triangles | 45.5 | 1.2 |
| Wall, 2028 triangles, 16 pieces | 12.6 | 14.5 (11 % more triangles come out) |
| Wall, 12 triangles, 12 pieces | 1.8 | 1.3 |
| Glass, 25 pieces | 2.6 | 1.8 to 2.6 |
| Sphere, 5120 triangles, 32 pieces | 101 | 75 |

Next: raise the pins when PR 78 is merged, then hulls and convex parts in the package `geometry`.
