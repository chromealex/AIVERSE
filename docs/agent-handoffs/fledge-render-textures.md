# fledge-render — stage 1: textures

Owner: render. Branch `claude/project-thread-nbcijd` from `claude/project-thread-85kgdi`, target `6.0.0`.

`engine/render/TextureCodec.cpp`, `ImageDds.cpp`, `ImageBlp.cpp` and the code in `TextureBcEncode.h` are gone; `engine/fledge/texture_*.fdg` has it, called by
`engine/fledge/TextureFiles.cpp` and `TexturePack.cpp`. What is different and the times are in `docs/fledge/render.md`.

- 160000 random blocks, 24000 random and spoiled KTX2, DDS and BLP files: the same as the C++, which ran with the address and undefined
  behaviour sanitizers. Four real JPEGs in BLP files (4:2:0, CMYK, grey, 4:2:2 with restarts): the same.
- 6000 random pictures packed in every format, their smaller levels and DDS files: the same, colours included (with the same C library).
- PASSED on Linux x64: `fledge_texture_files`, `fledge_texture_pack`, `nemi_ktx2_layers_test`, `nemi_dds_layers_test`,
  `nemi_texture_asset_test`, `fledge test` of the parts, `check_engine_genre_free.py`, `check_twin_catalog.py`.

NOT RUN: Studio, the client, graphics cards, MSVC, macOS, iOS, Android, WebAssembly, the whole suite.

Found in Fledge: a value read from a `[u8]` is not taken by a vector (`let r = b[0]` and `ivec2(r, 1)` gives FDG0006); `let r: int = b[0]` works.

Next: loading of models (`engine/render/Model*.cpp`).
