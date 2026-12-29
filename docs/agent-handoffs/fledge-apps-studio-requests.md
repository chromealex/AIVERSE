# Fledge, apps: rooms, MARKUP history, panels, properties of a map, requests of a preview

- Groups of the library of the editor: `building_rooms` (through `roomsStep`), `studio_map`, `studio_overlays`, `studio_preview`; plain
  calls: `apps/editor/fledge/{MarkupRecords,StudioPanels}.h`. New package `graphs` in `apps/editor/fledge/fledge.toml`.
- `StudioHost.cpp` asks for a preview's request with `previewStep`; its messages reach the page as they were.
- Files stay in C++ until `fs.is_link` is in the compiler of `engine/fledge/generated/VERSION`.

- `studio_layers` has the layers over the scene and `rowsThatFit`; `asset_names.fdg` works on the bytes of a text in place and answers
  with spots in it (`StudioTexts.h`).

| Check, x86-64 Linux, hand-made links of the changed objects | Result |
| --- | --- |
| `fledge test` of every new module | passed |
| Old C++ against Fledge: rooms, history of MARKUP, panels, quoted files | 235,580 comparisons, 0 differ |
| The same: camera, size, keys, touches and pads of a preview | 1,050,000 comparisons, 0 differ |
| The same: layers, rows of a message, names in texts | 450,000 comparisons; 356 refusals of a cell size with an exponent have another message |
| `StudioMapPropertiesTests` with the old and the new `StudioSession.cpp` | 5,228 answers, the same |
| CTest, whole build, other compilers, macOS, web | not run |

- `studio_viewport` checks what a page sends for the scene window; `StudioHost::viewportInput` reads it after that. Old against new with the
  same stand-in host: 400,000 requests, 0 differ.

Next: `StudioScene.cpp`, the rest of `StudioSession.cpp`.
