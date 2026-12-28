# fledge-apps, stage 5: pictures of UI kits

Owner: apps. Branch `claude/project-thread-cysi54`, after docs/agent-handoffs/fledge-apps-pictures.md, target `6.0.0`.

- `apps/editor/fledge/ui_tiles.fdg`: the six fixed looks, designs from a seed (with the numbers of `engine/core/Random.h`), shapes and
  controls. `ui_icons.fdg`: the fifty resources and the signs on buttons. `ui_art.fdg`: painted pictures cut out of their sheets, their
  shades, dyes and states, round plates.
- `tools/art2d` keeps the recipe, the manifest, the RCSS, the files and the layout of patches (`engine/ui/UiPatch.h`), which are data of
  engine C++ (`Json`, RmlUi).

Results (Linux container, GCC, -O3 for the Fledge code):

- The C++ before and Fledge with the same recipe, 668 random recipes of all styles, kinds, sizes, colours and states, and the gallery of
  100 painted buttons: pictures, parts, manifest and RCSS are equal byte for byte. The time is the same (45.5 s, before 44.8 s).
- `fledge test` 17 of 17. `tests/fledge/ui_kit.cpp`, compiled by hand, passes.

CTest `fledge_ui_kit` and `ui_sprites` pass (Release).

NOT RUN: `ui_sprites_mcp` (needs `nemimcp`), `nemi_tests`, a build in float mode, WebAssembly, MSVC, macOS, iOS, Android.

Next: the parts of `apps/studio-native` that only compute.
