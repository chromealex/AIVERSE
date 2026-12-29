# fledge-apps, stage 36: squares of a map in a shared document

Owner: apps. Branch `claude/project-thread-cysi54`, after docs/agent-handoffs/fledge-apps-build-settings.md, target `6.0.0`.

`map_tiles.fdg` (`MapTiles.h`) of `apps/editor/fledge` cuts a layer of a map into squares of 32 by 32 cells for editing together, finds the
ones that changed and puts them back. `MapCollab.cpp` keeps the document, the rows of entities and the errors. Base64 is Fledge's own.

Old and new code on random layers and damaged documents: 40 000 comparisons, 0 differences in documents, cells and in what is refused.
Different on purpose: a document that is wrong in more ways may name another of them. A layer of 512 by 512 cells: all squares 1.0 ms
(before 1.7), one change 0.54 ms (before 0.70), reading 0.87 ms (before 6.4).

Next step: the report of a pack, toolchains, layers of `MapDoc`.
