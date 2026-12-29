# Assets of Studio by their lasting names, and links repaired in models, in Fledge

Branch `claude/project-thread-mg3t7w`, lands in `claude/project-thread-85kgdi`. Stage after `fledge-apps-studio-lists.md`.

- `apps/editor/fledge/asset_index.fdg`: the records beside assets (`.meta`), the index by lasting name and by path, settings of imports with undo.
- `building_sources.fdg`: recipes of buildings that Studio has made, whether their textures and materials have changed, what a texture was baked from.
- `resource_edits.fdg`: edits of links in glTF, GLB, OBJ, MTL, DAE and materials: slots, bytes before and after for the history, large GLB files in pieces,
  several steps made as one.
- `asset_records.fdg`, `building_upkeep.fdg`: their functions can now be called from Fledge too; the groups of the editor library answer as before.
- No new functions for C++: the old files stay until their callers are Fledge (`docs/fledge/apps.md`, "Ready, waits for its callers").

| Check, x86-64 Linux | Result |
| --- | --- |
| `fledge test` of the editor library and of the new modules | passed |
| Edits, records, slots and patched texts beside the old headers, random and damaged files; a quarter of the rounds with files on the disk | 36,000 rounds, 0 differ |
| The index beside the old catalog on two equal projects that change between the steps (moved, copied, damaged records, links) | 3,300 projects of up to 15 steps, 0 differ |
| CTest, a real Studio, speed, files over 4 MB, other compilers, Windows, macOS, web | not run |

Differences that are meant:

- The index is only in memory, no longer in SQLite in `.aiverse-cache`: every caller reads the records anew before it asks, so the file was never used
  between runs. The records on the disk are the same.
- Folders are read by name: with several mistakes in a project the first by name is told, and a conflict names the two files in that order.
- A length of a tail in a damaged history that is no whole number is refused with the text for damaged records.

What the callers have to bring: the lock of writers around `rebuild` and `apply` (`ProjectAssetWriteLock.h`), the journal behind `publish`, 16 random
bytes for a new name, and real paths (without links) for the files of a history step; `fs.real` comes with PR 120 of chromealex/fledge.

Next: the rest of `apps/studio-native` that needs neither a renderer nor the C++ `Simulation`.
