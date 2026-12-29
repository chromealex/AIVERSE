# fledge-clients, stage 19: cuts, wounds and what breaks in the demo anatomy-fps-spas

Owner: engine. Branch `claude/project-thread-y0t1j4`, goes into `claude/project-thread-85kgdi`, target `6.0.0`.

- In the library `nemi_anatomy_fdg`: `cuts` (zones of joints, a skin cut into zones and pieces, shoes under trouser legs), `wounds` (lists of a
  skin by zone, a wound with its way out, what lies on it), `things` (a ray at a mesh, which piece stays and which flies, lines around zones,
  the turned box of a zone), `air` (sky, fog and lamps of the yard).
- `VividWoundMeshBrush.h` is gone; `VividMeshSlicer.h`, `VividWoundDeformer.h`, `VividWoundOverlayRenderer.h`, `VividActorLoader.h`,
  `ActorHitboxSync.h`, `DestructibleProp*.h` and `SofArenaLevel.h` hand over rows. `Called.h` has more kinds of rows.

Results (Linux container, x64):

- The old headers and the new ones with the same chance input, both built with Clang: 1.6 million rows of 24 made up skins (nodes, triangles,
  parts, middles of pieces, 1440 wounds with every corner after them), 14 400 rays, 120 blows with the bodies 20 steps later, 400 bodies with
  turned zones. No number differs; lines around zones differ by rounding only.
- `fledge_anatomy` passes, with sums over the new parts.
- Six scripted scenarios (`--smoke-scenario`) run to their end with exit code 0. The frames of the program before and after are the same to the
  pixel in five; in `humanoid-dismember-ragdoll` 8 pixels differ.
- Times are in `docs/fledge/clients.md`: the cut takes a quarter less, the rest the same.

Seen, not changed: the lists of a skin take the joints of a corner as joints of the skin, though they are places in the palette of its part.
With a palette that is not in order a wound looks for the skin in the zone of another joint first, and then in all.

NOT RUN: `nemi_tests` as a whole, the full build of the merged tree, a real GPU, VIVID actors in the demo (their files are not in the
repository, so skins were made up), MSVC and MinGW, macOS.

Next: the other demos and examples.
