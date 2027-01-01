# fledge-engine — stage 3: fonts

Owner: engine. Branch `feature/aiv600_fledge_engine`, target `6.0.0`. After docs/agent-handoffs/fledge-engine-unwrap.md.

- `engine/fledge/Font.h` reads TrueType and OpenType fonts with Fledge's package `glyphs`. The UI (`UiFont.cpp`),
  localization (`FontSet.cpp`), 3D text (`Outline.cpp`) and the labels of Studio (`StudioCaptionFont.h`) use it.
  `third_party/stb/stb_truetype.h` is gone; `stb_image.h` stays, and Dear ImGui keeps its own copy of the font code.
- The package is pinned at commit `22993e199a2cef116d82b95dbaa6e15624e32289` of Fledge, on its branch
  `claude/glyphs-bytes`. That branch is not merged there yet: keep it, or pin the merged commit.
- The family name of a font is UTF-8 now; before, letters outside ASCII were left out.
- The UI keeps the distances of pairs of letters, as a call into Fledge costs more than one into stb_truetype.

Two faults that the new test found, both in how the engine builds and calls the code:

- WebAssembly: with SIMD and LTO Clang gave functions vector parameters, and `setjmp` calls them through JavaScript, which
  fails. The generated C is now compiled with `-mno-simd128 -fno-lto` there. This could also have hit the simplifier.
- Windows: a `thread_local` of the program that frees the memory of the library at the end of a thread runs after the DLL
  gave it up, and breaks the heap. So every call frees at once (`detail::ThreadMemory` in `Call.h`).

Results (Linux container):

- 185 font files (TrueType, OpenType with CFF, collections; 137722 glyphs, 441560 pictures, 8972500 pairs): the same
  answers as stb_truetype 1.26 to the bit.
- `nemi_font_tests` with the recorded answers for five fonts, threads that share one, and broken files: OK on Linux, as a
  Windows program with the DLL under Wine, and as WebAssembly with the SDK and flags of the engine. The mesh tests: OK as
  WebAssembly with the new flags.
- CTest on Linux: `fledge_font`, `fledge_mesh_reduce`, `fledge_mesh_unwrap`, `i18n_text`, `ui_sprites`,
  `nemi_ui_viewport_tests`, `modeling_image_text`: OK. The runs of a label of Studio: the same as before.
- The whole suite, Studio itself, MSVC, macOS, iOS and Android: NOT RUN here, CI.

Next: zstd, navigation, spatial indexes.
