# Light from walls from frame to frame in Fledge

- `gi_queue.fdg`, `gi_world.fdg`, `gi_probes.fdg`, `gi_frames.fdg`, `gi_host.fdg` in `engine/fledge`: called by nobody yet. The headers they replace are in
  "Ready, waits for its callers" of docs/fledge/render.md. A renderer in Fledge asks `gi_host.shown` and takes `gi_frames.picture` or `gi_probes.picture`.
- Compared with the C++ of 71045111d8 by programs outside the tree: 6000 random scenes on the card, 6000 on the processor, 1500 worlds of pages, 3000 games
  with settings. The same calls and answers but for one text of a diagnosis (render.md). Tests of the modules pass.
- `GiCard.cpp`: a piece of geometry that was refused before anything was sent leaves what the card has valid, as in the C++ before.
- Not measured: speed. Not tried: a real graphics card.
- Next: casters that move (`GiGpuCasterRefitMetal.h`, `GiGpuClusterCasterBatch.h`, `GiGpuDeformedCasterBatch.h`) and leaves with holes (`GiCpuAlpha*.h`).
