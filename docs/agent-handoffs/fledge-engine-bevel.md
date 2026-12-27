# fledge-engine — stage 6: bevels and symmetry

Owner: engine. Branch `feature/aiv600_fledge_engine`, target `6.0.0`. After docs/agent-handoffs/fledge-engine-navigation.md.

- `engine/fledge/bevel.fdg` replaces sharp edges by flat or round strips. The modifier `bevelEdges` calls it through
  `engine/fledge/Bevel.h`.
- `half` in `solids.fdg` (`cutHalf` in `Solids.h`) cuts a mesh at a plane for the modifier `symmetrize`. The mirror image is
  still made in C++, as are `reflect`, snapping and placing on a surface.
- The C++ of both is gone from `libraries/modeling/Edges.cpp`; the checks of the options stay there.

Results (Linux container):

- 1500 random bevels (boxes, cylinders, spheres, cones, results of booleans, rough ground; 2504108 triangles) and 1500
  halves (180 of them refused as empty): the same as the C++ to the bit. Bevels took 0.58 s instead of 1.11 s, halves
  as long as before.
- 9 recorded cases in `tests/fledge/bevel.cpp`: OK on Linux, as a Windows program under Wine and in WebAssembly (node).

A fault of all stages, found and repaired here: the compiler writes the size of array items into the C as a number. The
C for 64 bits was used for WebAssembly too, where arrays of texts, arrays and structs then lost items. The first run of the
bevel test in WebAssembly showed it. `tools/fledge/generate.py` now makes the C for both sizes of a pointer and joins them;
where they differ both stay, behind `__SIZEOF_POINTER__`.

With the new C:

- `ctest -R "^(fledge_|modeling_(edges|mesh_ops|examples|script|parts|generators|joints|curves|volume_csg|volume_fields))"`:
  15 of 15 passed (Linux, GCC).
- The five programs of `tests/fledge` (reduce, unwrap, font, solids, bevel): OK in WebAssembly and under Wine.

NOT RUN: the whole suite, `modeling_authoring`, `modeling_asset_pack`, Studio, MSVC, macOS, iOS, Android (also its 32-bit
ARM), `nav_generation` in WebAssembly with the new C, other WebAssembly programs of the engine.

Next: the other leaves of `libraries/modeling` (curves, mesh operations, generators), then path search over the mesh.
