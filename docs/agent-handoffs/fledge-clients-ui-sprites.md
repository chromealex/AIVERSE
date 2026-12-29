# fledge-clients, stage 51: sheets of UI pictures

Owner: tools and demos. Branch `claude/project-thread-y0t1j4`, goes into `claude/project-thread-85kgdi`, target `6.0.0`.

- `apps/editor/fledge/ui_sprites.fdg` reads and checks a recipe, plans the sheet and names the artwork it needs, draws place by place, writes manifest and
  styles, makes the gallery and reads the words of `nemi_ui_sprites`. `UiKit.h` has only these calls now.
- `tools/art2d/UiSprites.cpp` keeps what a host does: the embedded artwork, decoding it once, writing a new directory. `UiPaint.*` and `UiControls.*` are gone.
- The records of `tests/fledge/ui_kit.cpp` are now tests of `ui_sprites.fdg` with the same two numbers.

Results (Linux container, x64), old against new: 5,000 random recipes and the gallery, 0 differences; 17 calls of the program with the same files, output
and codes; 20 tests of the module pass.

NOT RUN: the common build and tests, the CTests `ui_sprites`, `ui_constructor_review` and `ui_sprites_mcp`, the web example, Windows, macOS.

Next: other programs of `tools/`.
