# fledge-apps, stage 51: icons of a game

Owner: apps. Branch `claude/project-thread-cysi54`, after docs/agent-handoffs/fledge-apps-road-edit.md, target `6.0.0`.

- `apps/editor/fledge/app_icons.fdg`: the settings `icons` of game.json, how an icon is drawn, the files of iOS, Android, macOS, Windows,
  Linux and the web with their texts, warnings, previews and their sheet. `tools/branding/Icons.cpp` (472 lines before, 274 now) reads
  and writes files; a picture that is asked for twice in a run is drawn once.
- The lists of sizes are in Fledge; `Icons.h` had them only for tests, which now name the sizes themselves.
- `icon_art.fdg`: the mark of the engine is drawn by spans of a row, not by asking for each sample. `pictures.fdg`: opaque pictures and
  empty targets are copied without mixing.
- The short name of a web manifest no longer cuts a letter of several bytes.

Results (Linux container, GCC): 5000 random settings with their warnings, and 26 runs for all platforms (about 960 files, with sheets) are
the same bytes as those of the C++. `tests/fledge/app_icons.cpp` has the digest of the C++ (cd2b4a1208705f55). The mark is the same for 80
sizes from 1 to 1040. Best times before and now: an icon of 512 pixels 19.3 and 13.1 ms, 1024 pixels 57.8 and 32.3 ms, 180 pixels 8.3 and
7.5 ms, small ones equal; the mark for those 80 sizes 4.18 and 0.13 s (one of 1024 pixels took 575 ms).

NOT RUN: the full build and CTest of this stage, WebAssembly, MSVC, macOS.
