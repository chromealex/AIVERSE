# fledge-apps, stage 40: layers of a map as texts

Owner: apps. Branch `claude/project-thread-cysi54`, after docs/agent-handoffs/fledge-apps-agent-work.md, target `6.0.0`.

`cell_rows.fdg` (`CellRows.h`) of `apps/editor/fledge` reads and writes the rows of cells, levels, resource fields and regions of a map
document, for flat maps and for the faces of planets, and the discs and rectangles of old maps. `apps/editor/core/MapRowsJson.h` is
between it and `Json`. `MapDoc::parseJson` and `toJson` keep players, objects, roads and what the editor does not know.

Old and new code: 20 000 random maps with rows of wrong length and wrong kinds, 0 differences, read and written with and without layers.
512 by 512 cells with two fields: reading 4.8 -> 1.2 ms, writing 5.0 -> 3.5 ms (other builds ran beside it).
A letter with the code 0 in a row is no cell now; before it was a cell without a kind.

Also here: the rows of game data are `ShortRow` in the library, because poses have a `Row` too and its C name had changed under them.

Run here: tests/fledge/editor_cell_rows.cpp by hand. Not run on this commit: the full build, nemi_tests.

Next step: the report of a pack, heights and corners of `MapDoc`.
