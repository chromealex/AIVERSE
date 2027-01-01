# fledge-apps, stage 26: links between the files of a project

Owner: apps. Branch `claude/project-thread-cysi54`, after docs/agent-handoffs/fledge-apps-speed.md, target `6.0.0`.

- `apps/editor/fledge/asset_links.fdg` (through `AssetLinks.h`): which file a link of a glTF, OBJ, MTL or Collada model means, the link
  for a file at another place, whether links still hold after files moved, links in the text of models, paths in maps and rules, what a
  file leads on to. `apps/studio-native/StudioAssetReferences.h` keeps reading files, budgets, the plan of repairs and answers.
- Models and saved maps go to Fledge as text; Studio no longer makes a tree of `Json` for each. All files of a fence are asked at once.
- `studioDocumentNamesAsset` stays C++: it walks one open `Json`, and writing that out as text would cost three times its time.

Compared with the header before on random projects (models, maps, moves, repairs, graphs; 4 seeds, 160000 answers and 280000 paths):
0 differences. StudioAssetTransferTests passes, built by hand on Linux with SQLite. tests/fledge/asset_links.cpp passes.

| Part | C++ before | Fledge |
|---|---|---|
| Path of a glTF link | 0.75 us | 0.19 us |
| Links of 120 models | 45-58 ms | 10-12 ms |
| All links of a project with 7 maps | 75-78 ms | 36-39 ms |
| Fence of a move: 1 path; 51 paths | 11; 217 ms | 9; 26 ms |
| What two moves break among 960 links | 1.5-2.0 ms | 0.7-0.9 ms |
| Everything that follows from a file, 20000 links | 25-32 ms | 1.8-2.3 ms |

Linux container, GCC, -O3, while the machine was building.

Not run: Studio itself, WebAssembly, MSVC, macOS.

Next step: the plan of repairs and the rest of the operations on JSON documents of the editor.
