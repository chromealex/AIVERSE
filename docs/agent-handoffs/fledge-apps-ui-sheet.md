# Fledge, apps: stage 61, the sheet of a whole UI kit

- `apps/editor/fledge/ui_sheet.fdg` knows the places of the controls and resources of a kit, writes its styles, the rectangles of its sprites
  and the words of a generated design, draws the sheet, and makes one picture of a painted kit from its artwork.
- `tools/art2d/UiSprites.cpp` keeps the check of the recipe and the writing of files; `UiPaint.cpp` only unpacks the artwork.
- One place is drawn in a call, so that the memory of the last one serves the next: a whole sheet in one call was 15 % slower.
- `tests/fledge/ui_kit.cpp` has the words of all four sheets and painted pictures in its digest.

Compared outside of the tree with the code from before: 256 kits of all eight styles, plain and expanded, in both scales, and the gallery of
100 buttons are the same in pixels, styles and manifest. Time in ms before and now: candy 8.3 and 8.1, candy expanded 2x 66.9 and 65.5,
generated expanded 2x 69 and 69, painted expanded 2x 39 and 39.

Not run: the full build, CTest `ui_sprites`, Windows, macOS.

Next: `UiArtData` holds the artwork; decoding PNG is still C++.
