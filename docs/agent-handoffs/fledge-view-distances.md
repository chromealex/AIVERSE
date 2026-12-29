# fledge-view, stage 10: volumes of distances and little clouds

Owner: view, fx, ui. Branch `claude/project-thread-fwc56w`, into the port branch, target `6.0.0`.

- `engine/fledge/distance_lattice.fdg`: checks, samples, cells in a wall. `volume_files.fdg`: SDFB, SPVT, JSON, bricks of a sparse cloud.
- C++ shell: `engine/fledge/VolumeFiles.cpp` (in `nemi_fledge`, so `nemi_sdf_bake` needs no effects library). The headers `SpectraSdfBinary.h`,
  `SpectraStaticSdfVolume.h`, `SpectraParticleVolumeTexture.h` hold structs and declarations.
- `json_tree.decimals(x, places)` and `digests.crc32_start` are new.
- Still C++: `SpectraSdfFileIO.h` (needs a check for links in std `fs`), `SpectraSharedSdfGpuCache.h` (goes with the GPU particles), the baking
  itself in `engine/bake/MeshDistanceGrid.h`.

Differences and measurements: docs/fledge/view.md. Not run: a phone.

Next: the stages of GPU particles.
