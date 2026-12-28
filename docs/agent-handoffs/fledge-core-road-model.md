# Fledge, core: meshes of roads

`road_model.fdg` makes all that a network of roads is drawn from. `engine/fledge/RoadModel.h` hands it over as plain numbers,
`engine/roads/RoadModel.h` (`buildRoadModel`) adds the looks of the kinds of roads and the bridges of the C++ generator. Neither needs a GPU.
`engine/roads/RoadView.cpp` went from 2947 lines to 912 and keeps textures, uploads, weather and drawing.

- The order of triangles is that of the old code.
- C functions may not give arrays (FDG0019), so a bridge comes number by number and the whole result is one row of `f32`.
- An error of the ground function or of the bridge generator waits in the C++ wrapper and is thrown after the call.
- The old code could run without end and take all memory: a verge tile whose end was rounded to its beginning. Found by the comparison with
  random cell sizes, cured in `road_strips.fdg`.
- `emitRoadBridgeSpanGeometry` is now `roadBridgeRow`: the bridge is bent along its road in Fledge.

Checks on Linux x64, old C++ (with the cure for the endless loop) against Fledge, 900 random networks with 9.7 million triangles, exact mode:
corners differ by less than 0.002 cells except for 1287 of 29 million, colours by one step at most, height tiles the same but for 39 of
41 million cells. The rest are triangles without area, whose side is a matter of rounding, and limits that a value just passes or not. The old
code rounded places along a road to 1/65536, the new one does not. Time: 11.8 s before, 9.8 s now. `tests/fledge/road_model.cpp` compares three networks
with numbers recorded from the old code.

`nemi_roads_view` builds. CTest `fledge_road_paint`, `fledge_road_net`, `fledge_road_model`, `bridge_world_integration`: 4 of 4 pass. WebAssembly
runs `tests/fledge/road_model.cpp` with PASS. After the merge of the media area: 30 of 30 built tests of Fledge, voice and sound pass (8 Fledge tests
and `voice_chat` were not built here, `voice_mcp` needs the program `nemimcp`, which was not built).

NOT RUN: a client or Studio with roads, GPU backends, the float mode of the meshes, MSVC, macOS, iOS, Android, the whole suite.

Next: fonts, the rest of `engine/markup`, `engine/pack`, spatial search and navigation.
