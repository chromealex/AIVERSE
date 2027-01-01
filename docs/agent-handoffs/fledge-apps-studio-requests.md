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
- `agent_session`: the whole functions of the old and the new `StudioSession.cpp` ran beside each other with stand-ins for histories, files and
  connection: policies 38,697, steps and batches 60,000, calls 60,000, pictures 60,000, results of calls 60,000, starts 4,000. Differences: a
  page number with an exponent (118) gets "Invalid history page"; of two mistakes in `studio_asset_dependencies` the number is named first.
  `StudioOwnerHistoryTests` passed. 2,000 changes of an agent (the most) are looked up in 2.5 ms.
- `studio_lamps`: 40,000 random maps with 49,646 lamps, old against new, 0 differ (numbers within 8e-6). `studio_runtime`: 200,000 searches and
  values, 0 differ. `StudioAuthoredLightsTests`, `StudioLightPreviewMathTests` and `runtime_vitals_test` passed by hand-made links.
- `studio_nature`, `scan_cards`, `studio_objects`: old functions against new ones, wind 200,000, nature 200,000, scans 400,000, rows of objects
  200,000: 0 differ. Links 183,152: 11 differ, all for a component or field that stands twice in the same JSON object.
- `studio_brush`, `studio_regions`, `studio_rules`, `studio_play`: the branches of the old `StudioSession.cpp` against the new ones in a stand-in
  session, answers, errors and the whole map compared: brush 108,000, regions 180,000, rules 210,000, play changes 96,000: 0 differ. The old
  readers of the actor config and `ws_.call` were stand-ins. NOT RUN: CTest, whole build, MSVC, macOS, web.
- `host_requests`: the old branches of `StudioHost.cpp` against the new ones with stand-ins for the panels, the operations and the renderer:
  requests of panels, cameras and captures 210,000, nature 100,000, finished drags 100,000: 0 differ. Wrong nature requests now throw
  `std::runtime_error` in place of `std::invalid_argument`, with the same text.
- `flat_marks`, `planet_status`: the old drawing code of `StudioScene.cpp` against the new one over 60,000 random cameras (9.2 million
  triangles, the same bits), the line under a planet for 60,000 random snapshots: 0 differ. 200 arrows of a picture 50 -> 8 us (the camera's
  matrix was made anew for each place), the line 1.4 -> 3.6 us. Marks at places that are not finite are not drawn now.
- `flat_hand`: the old `StudioPanelInput` against the new one, 375,000 samples and 293,000 events: 0 differ, a sample takes 4.7 -> 4.8 us;
  `StudioPanelInputTests.cpp` linked by hand passes. `human_requests`: old branches against the new ones, 400,000 requests: 0 differ; wrong
  requests throw `std::runtime_error` with the same text. `asset_records`: two programs with the old and the new `StudioAssetCatalog.cpp` do
  the same 1,200 edits on a small project: the same answers, errors and files.
- `live_forest`: the whole old drawing of the forest against the new one with a stand-in renderer, 2,000 pictures of random forests with up to
  1,500 plants, 17.5 million numbers that go to the renderer: 0 differ; a picture 1.08 -> 0.57 ms.
- `panel_rules`: the old branches against the new ones, 250,000 requests: 0 differ (the same texts; wrong ones throw `std::runtime_error`
  everywhere). Smaller pictures of captures now come from `pictures.averaged`: the mean is rounded, not cut, so a colour may be 1 higher;
  3000x2000 to 768: 26 -> 19 ms, to 2000: 48 -> 70 ms (to speed up later). A list of 500 textures takes 4.8 ms.
- Fixed: undo of one change of an agent read its links after they were gone (`StudioSession.cpp`, since the rules for the agent moved).

Next: the rest of `StudioScene.cpp`, the rest of `StudioSession.cpp`.
