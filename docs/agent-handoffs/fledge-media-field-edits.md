# fledge-media — edits of fields from afar, regions of a world on several servers

Owner: engine. Branch `claude/project-thread-d9hega`, goes into `claude/project-thread-85kgdi`, target `6.0.0`. After fledge-media-sound-files.md.

- `field_edits.fdg`: packets of `engine/net/physis`, what an editor asks and when, what a server answers and learns after a tick, the bytes of
  its journal, all texts. `FieldEdits.h` is the way there from C++.
- `world_regions.fdg`: owners of regions, the region that moves, the servers that hear of an entity, what is near a point, packets of
  `engine/net/shard/WorldShard.cpp`.

Checks: `tests/fledge/field_edits.cpp` and `world_regions.cpp` were built with the old C++ and with Fledge: the same sums, which the tests hold
(deterministic numbers; with floating numbers the worlds are only run). `physis_remote_edit`, `physis_admin_journal` and `world_shard` as before.

Times: docs/fledge/media.md.

NOT RUN: MSVC, MinGW, macOS, iOS, Android, a browser, Studio.

Left in C++: entities, components as bytes, the message of a tick, the journal of a world (`engine/world/RegionWal*`), the admin socket.

Next: what waits for the next compiler, `Online.cpp` and the documents of the city with `Json`, what is left of video and input.
