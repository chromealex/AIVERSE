# Fledge, apps: rooms, MARKUP history, panels, properties of a map, requests of a preview

- Groups of the library of the editor: `building_rooms` (through `roomsStep`), `studio_map`, `studio_overlays`, `studio_preview`; plain
  calls: `apps/editor/fledge/{MarkupRecords,StudioPanels}.h`. New package `graphs` in `apps/editor/fledge/fledge.toml`.
- `StudioHost.cpp` asks for a preview's request with `previewStep`; its messages reach the page as they were.
- Files stay in C++ until `fs.is_link` is in the compiler of `engine/fledge/generated/VERSION`.

RESULTS
