# fledge-render — stage 8: files of scans made of soft points

Owner: render. Branch `claude/project-thread-nbcijd`, target `6.0.0`. After docs/agent-handoffs/fledge-render-animation-4.md.

- `engine/fledge/splat_files.fdg` reads PLY, `.splat` and `.spz` 1 to 4, `splat_aspl.fdg` reads, streams and writes `.aspl`, `splat_gltf.fdg` reads
  glTF; `splat_cloud.fdg` has the cloud, its order and chunks, and the edits. `ply.fdg` is the head of a PLY for scans and for models.
- `engine/render/splat/SplatImport.cpp` hands lists over and is the only C++ of this left; `SplatSpz.cpp`, `SplatAspl.cpp`, `SplatGltf.cpp`,
  `engine/render/GltfRead.h` are gone.
- `tests/fledge/splat_files.cpp`: random files of all formats, with sparse numbers, gaps, nodes, faults. Old against new: 36 000 cases with six seeds,
  the same messages, sizes and bits of every number.
- `tests/render/splat_import.cpp` wrote gzip with a checksum of 0; std `inflate` checks it, so the test writes the real one.

Speed and what differs from before: docs/fledge/render.md, "Scans made of soft points". Slower than before: `.splat`, glTF with uneven nodes.

Checked on Linux, GCC, Release: `ctest -R "splat|fledge_model"` passes, without the two tests on a GPU and `splat_ops`, which
starts the `nemimcp` binary; `apps/editor/core/SplatOps.cpp` compiles.

NOT RUN: a frame, Studio, the client, MSVC, macOS, iOS, Android, WebAssembly.

Next: projection, light and stand-in shapes of scans.
