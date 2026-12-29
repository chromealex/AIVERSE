# Leaves with holes and triangles that move, for light from walls

- `engine/fledge/gi_holes.fdg`, `gi_movers.fdg`; `caster_refit.holds` is public now. Called by nobody yet: headers in "Ready, waits for its callers" of
  docs/fledge/render.md. With them all `Gi*.h` of engine/render have their code in Fledge.
- Compared with the C++ of 71045111d8 by programs outside the tree: 34,000 scenes of leaves, grains and relief (1.3 million rays), 40,000 frames with
  movers (17,900 encoded, 3 million calls of the device). The same hits, calls and answers. Two known differences are in render.md. Module tests pass.
- Not tried: a real graphics card. `tests/fledge/light_card.cpp` was not run after the last change of `GiCard.cpp`, only checked for syntax.
- `GiModelGeometry.cpp` (a model as light sees it) still walks a C++ model; its calculations are in `moved_vertices.fdg`. It goes with its callers in
  apps/renderbench and Studio.
