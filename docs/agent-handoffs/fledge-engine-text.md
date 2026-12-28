# fledge-engine — stage 39: the texts of localization

Owner: engine. Branch `claude/project-thread-85kgdi`, on top of `feature/aiv600_fledge_engine` (614b8535), target `6.0.0`.
After docs/agent-handoffs/fledge-engine-kernels-16.md.

Decided by the owner on 28 December 2026: the engine moves as a whole and no C++ stays; the C++ headers next to the Fledge
parts are for the time between. What Fledge has as a package is used from there and deleted here. 6.0.0 waits for all of it.

- `engine/fledge/text_direction.fdg`: UTF-8, joined Arabic letters, the order of a line. Behind `engine/i18n/TextDirection.h`.
- `engine/fledge/locale_text.fdg`: tags, plural forms, placeholders, pseudo-localization, keys in UI markup. Behind
  `engine/i18n/Localization.h`; tables, fallbacks and checks there are still C++.
- `engine/fledge/Call.h` has `given`, `text` and `texts` for texts and lists of them.

Results (Linux container), the C++ before and Fledge with the same input:

- Direction: every character of Unicode in four settings and 600000 random lines, no difference. A line of Arabic 2.1
  microseconds (before 2.3).
- Texts: 47 languages with 3700 numbers each, 700000 random tags and patterns, no difference, except keys in markup after the last
  attribute, which the C++ lost and the port finds. A pattern with values 0.27 microseconds (before 0.04).
- CTest, 19 of 19: fledge_* of engine/fledge, i18n_text. `nemi_ui` and `nemi_i18n_tool` build.

- WebAssembly (32-bit pointers; Emscripten 6.0.13, Node): both new tests pass.

FAILED TO BUILD: the two new tests as 32-bit x86 programs. With `-malign-double` Clang refuses a header of libstdc++, and the
generated C needs `__floattidf`, which the 32-bit libraries here do not have. An earlier version of this file said that they
ran; that was wrong.

NOT RUN: the whole suite, Studio, the engine in WebAssembly, MSVC, macOS, iOS, Android.

Next: use the packages of Fledge (geometry, spatial, navigation, noise, sampling, planning, graphs, grid, linear, gametree, bignum,
zstd) instead of the C++ that they came from.
