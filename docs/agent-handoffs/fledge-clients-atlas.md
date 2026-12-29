# fledge-clients, stage 43: texture atlases

Owner: tools and demos. Branch `claude/project-thread-y0t1j4`, goes into `claude/project-thread-85kgdi`, target `6.0.0`.

- `apps/editor/fledge/atlas_build.fdg` does all of `buildAtlas` but reading pictures and writing the files of the pages. One call,
  `fledge::drawAtlases`; C gives it functions that read a picture and make room for a page.
- `apps/editor/fledge/atlas_pages.fdg` is a link to the module of the engine, for the rows of an outline.
- `atlasSeen`, `atlasDraw` and `atlasPageName` of `Atlas.h` are gone; only `buildAtlas` called them.

Results (Linux container, x64): 27 000 random games, no differences. `tests/fledge/atlas.cpp` and `atlas_rules.cpp` give their recorded digests.
Times are in `docs/fledge/clients.md`.

NOT RUN: `nemi_tests` (atlas tests of `tests/tests_content.cpp`), a build of a game with `nemibuild`, Windows, macOS.

Next: `tools/mcp/main.cpp`, `tools/models/ModelConvert.cpp`, `tools/nemibuild/main.cpp`.
