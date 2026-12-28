# fledge-apps, stage 16: the mark and the page of a project file

Owner: apps. Branch `claude/project-thread-cysi54`, after docs/agent-handoffs/fledge-apps-planet-map.md, target `6.0.0`.

- `apps/editor/fledge/icon_art.fdg` behind `apps/editor/fledge/Pictures.h`: the default icon of the engine (`defaultIcon`), and the
  page, band and soft edge of `projectDocumentIcon`. Reading of `icons` in game.json and lists of sizes stay in C++ (Json).

Results (Linux container, GCC, -O2), the C++ before against Fledge: 16 sizes of the mark and 72 pages with and without logos: the
same bytes. The mark of 1024 x 1024 takes 0.69 s, before 0.41 s (once in a build of a game without its own icon).
`tests/fledge/pictures.cpp` has the numbers of the C++ and passes, linked by hand. `fledge test` 2 of 2.

NOT RUN: a real package with these icons, MSVC, macOS.
