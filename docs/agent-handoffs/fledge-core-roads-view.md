# The view of roads in Fledge

Branch `claude/project-thread-5t7520`, lands in `claude/project-thread-85kgdi`.

- `engine/fledge/road_view.fdg`: the state of `RoadView`: the map and its weather, kinds, materials, `prepare`, `commit`, `abandon`, the ghost of an
  editor, rain, what is drawn, heights for wheels, `take_over`, the promise to the shadow of the sun. `Host` is all that it needs of the engine.
- `road_kinds.fdg`: kinds of roads for the other modules. `road_bridge.fdg`: bridges straight from `house_bridge.fdg`. `road_decks.fdg`: ways for vehicles.
- `sun_solids.fdg`: `SunShadowSurfaceSource.h` and `SunShadowRigidPose.h`, for all owners of models that stand still.
- `road_model.fdg`, `road_data.fdg`, `road_lines.fdg` and `recipe_file.fdg` now also give values (`built`, `network`, `said`, `way`, `scheme`); the rows for C++ are made
  of them.
- No new functions for C++. The old files stay until their callers are Fledge: `docs/fledge/core.md`, "Ready, waits for its callers".
- Checked: 24 random maps (bends, junctions, sixteen kinds of bridges, entrances, stops, rain, models beside the road) through the old `RoadView` with a
  device that records and through the module: vertices with tangents, parts, sheets, painted carriageways, places of models, counts, decks and 200 heights of
  each map have the same sum (`road_view.fdg`, last test number). Failing at every call of the card leaves the shown roads and no lost memory.
- Different on purpose: a failed ghost or a failed rain gives an error like failed roads do; before, a host without steps only got a warning.
- Not run: `nemi_tests`, a real frame, speed.
- Next: sessions of `engine/neural`.
