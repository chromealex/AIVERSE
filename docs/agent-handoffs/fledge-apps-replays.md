# fledge-apps, stage 29: files of recorded effect replays

Owner: apps. Branch `claude/project-thread-cysi54`, after docs/agent-handoffs/fledge-apps-telemetry.md, target `6.0.0`.

`apps/editor/fledge/replays.fdg` (`Replays.h`) finds the files that the graph of a replay, a glTF, an OBJ or an MTL names, gives moved
files their new names, and holds the checks of paths, GUIDs, GLB headers and the fingerprint. It reads documents and links with
`asset_links.fdg`. `SpectraGraphOps.cpp` keeps the files on disk, the plans and `validateReplayPreset`, which needs the number of the
simulation.

Old and new code on random documents, 4 seeds, 800000 checks: 693 differ, of two kinds. A link to a folder is refused earlier (see
"Differences" in docs/fledge/apps.md), and new names no longer count how deep a graph is, because the check of its files does.

Before and now (Linux container, GCC, -O3, while the machine was building):

| Part | C++ before | Fledge |
|---|---|---|
| Files of a graph of 400 nodes | 173 us | 93 us |
| Files of a graph of one node | 0.25 us | 0.38 us |
| New names in that graph of 400 | 343 us | 338 us |
| Files of an OBJ of 1 MB | 5.2 ms | 1.1 ms |
| Fingerprint of 1.6 MB | 1.58 ms | 1.57 ms |

Next step: the other operations of the editor and tools/nemibuild.
