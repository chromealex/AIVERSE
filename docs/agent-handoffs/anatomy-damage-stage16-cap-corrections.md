# Mesh fracture: cut caps stay closed (2026-12-22)

Branch `feature/fix_mesh_cut_lids_rebased`, base `2d2cccc4b1` (first made as `feature/fix_mesh_cut_lids` on `9ab57827cf`). Approved by the owner on 22 December as a branch of its own; not
merged. Only the two cap headers and their test change.

**Problem.** `sliceMeshByPlane` and `clipMeshToPositiveHalfSpace` left some pieces open. Repeated cuts, as in a Voronoi
fracture, then tore such a piece further, and its volume came out wrong. It was found when the algorithm was rewritten in
another language and compared with this one.

**Corrections**, in `MeshCapTriangulator.h` and `MeshPolygon2D.h`:

- At a vertex with several outgoing edges the contour takes the leftmost turn, so areas that touch at a vertex stay apart.
- The bridge to a hole starts only from an edge that faces the hole, picks the right copy of a vertex that an earlier
  bridge lists twice, and ends at the first vertex on a ray that runs along an edge.
- An ear is refused when another strand of the outline enters it at a shared corner.
- Triangles without area are kept, clipping goes on to the end, and contours without area are closed: their edges have
  neighbours that need them.
- A hole finds its area by edge midpoints; its first vertex may lie on the outline.
- Vertices of one weld cell get one position, or the next cut parts them.

API and formats are unchanged. A cap may now hold triangles without area. `analyzeMeshTopology` counts them as
degenerate and leaves their edges out, so `isWatertightManifold()` can be false for a piece that is closed.

**Measured** on 7,947 random awkward bodies (cube clusters, nested boxes, tori, prisms; many sites on a grid), arm64 Mac,
`-O2`, before and after:

| | Before | After |
|---|---|---|
| Pieces with open edges, of 60,108 | 2,388 | 2 |
| Bodies whose pieces lose over 0.1 % of the volume | 785 | 0 |

The two that are left come from welding float positions by cells: two copies of a vertex can fall into different cells.
That is outside this change.

Processor time, best of 60, old and new alternating: Voronoi fracture of a 2,048-triangle wall into 16 cells 8.4 and 8.6 ms;
one cut with many touching holes 4.9 and 2.6 ms.

**Tests.** `testCapsStayClosedUnderRepeatedCuts` in `tests/libraries/mesh_fracture_tests.cpp` cuts 300 cube clusters into
1,538 pieces. With the old headers 410 pieces are open and 127 bodies lose volume, and the test fails; now 0 or 1 piece is
open, depending on how the compiler contracts multiplications, and no body loses volume. The whole test also passed under
AddressSanitizer and UBSan. The hash of the glass sample changes; it is printed, not compared.

**NOT RUN.** Mac quick, Windows, Linux.
