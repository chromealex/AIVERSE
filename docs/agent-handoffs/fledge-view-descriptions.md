# fledge-view, stage 20: descriptions of the ground, shores and planets

Owner: view, fx, ui. Branch `claude/project-thread-fwc56w`, into the port branch, target `6.0.0`.

- New: `engine/fledge/view_fields.fdg`, `terrain_look.fdg`, `mark_look.fdg`, `shore_types.fdg`, `planet_file.fdg`, exports in `exports/view_data.fdg`; C++ sides in
  `engine/view/fledge` (`TerrainLook.cpp` replaces `GameTerrainLook.cpp`). `fog_look.fdg` uses the same readers.
- Shared: `TextSpot.to` of a list or an object is the row after it; `JsonRows` keeps its rows and texts in `JsonRoom`.
- Compared with the old C++ on 45000 random descriptions with GCC and 4000 with Clang: no difference.

Not run at this commit: the full build and its tests, Metal, a phone. Measurements: docs/fledge/view.md.

Next: GameLook (looks of units), then keyboard and fonts.
