# Documents of roads in Fledge

- `engine/fledge/road_types.fdg` has the kinds of roads that come with the engine and reads those of a game; `road_data.fdg` reads and writes
  the network of a map. `RoadTypes.cpp` and `RoadNetworkData.cpp` only hand the rows over.
- Gone from `RoadNet.h`: `builtinRoadTypesJson`, `roadTypeToJson` and the names of surfaces, barriers and curbs. `roadTypesToJson(rules)` gives
  what `road_types` of the Studio shows.
- Checked against the old C++ in both modes of numbers: 4000 documents of kinds and 6000 networks, good and broken, gave the same values, errors
  and written documents. `fledge_road_data` keeps a part of it.
- Found on the way: `json_tree.places` stopped on numbers above 9.2e12; now it writes every f64.
- Speed: `docs/fledge/core.md`. Slower: a network of 20 edges, 0.0196 instead of 0.0157 ms.
- Not run: Studio, `rules_lint` in a whole build, Windows, macOS, phones, web.
- Next: `RoadView.cpp` stays until the graphics API is Fledge.
