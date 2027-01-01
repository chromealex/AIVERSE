# fledge-engine — stage 45: zstd is a package

Owner: engine. Branch `claude/project-thread-85kgdi`, target `6.0.0`. After docs/agent-handoffs/fledge-engine-gametree.md.

- Package `zstd` of Fledge took the place of `third_party/zstd` (76000 lines of C). `engine/fledge/Zstd.h` calls it: `unzstd`,
  `zstd`. It reads and writes the packs, KTX2 textures, STRATA pages and splat files as before; files made before stay valid.
- One library for reading and writing, so the targets `nemi_zstd` and `nemi_zstd_dec` and the option `NEMI_ZSTD_ENCODER` are
  gone. Every build can write compressed pages and splats now, `compactCompression()` and `splatAsplCanCompress()` went too.
- Levels go from 1 to 9. Higher ones in projects and rules stay valid and count as 9. Release packs take 9 (before 19); Studio
  offers up to 9.
- `unzstd` clears its own copy of the content after use, as packs of protected builds go through it. What the package itself
  used in between is only freed.
- Data of 2 GB and more in one file is not compressed and not read. Before there was no such limit.

Results (Linux container):

- Zstd 1.5.6 and the package on the same data: 3600 random texts packed by the old library with levels 1 to 22, with and without
  checksum, size and small windows, are all read right; the old library reads all that the package packs. Of 21600 damaged ones the
  package took none that the old library refused, and refused 429 that the old one took. No crash.
- Size and time, old level 19 and package level 9. Font of 513 KB: 221 and 237 KB. JSON of 1 MB: 200 and 216 KB. Mesh of 13.7 MB:
  6.31 and 6.81 MB, packed in 3.3 and 17 s, read in 21 and 89 ms. So release packs grow by 6 to 8 % on these and reading takes 3
  to 5 times as long.
- `tests/fledge/zstd.cpp` records a digest of what the package packs; x64 and WebAssembly give the same.
- CTest: `fledge_zstd`, `splat_import`, `splat_project`, `volume_blocks`, `strata_disk_pages`, `ktx2_layers`, `ktx2_transcode`
  pass. `tests/notices/notices_test.py` passes.
- `nemi_tests` as a whole: 280964 checks, 0 failed. Among them are packs, chunks, atlases, KTX2, damaged packs and packs of
  protected builds.

NOT RUN: the whole suite, `examples/world/building-caverns-web`, `tests/pulse/ios_metal.py`, the type check of Studio's web part
(no packages installed here), loading times of a real game, MSVC, macOS, iOS, Android.

Next: headers of `engine/spatial` and `engine/nav` that only tests call and that the packages `spatial` and `navigation` have.
