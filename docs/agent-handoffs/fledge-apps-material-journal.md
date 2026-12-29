# Journal of new materials of buildings, in Fledge (stage 134)

Branch `claude/project-thread-cysi54`, lands in `claude/project-thread-85kgdi`. Stage after `fledge-apps-move-journal.md`.

- `apps/editor/fledge/material_journal.fdg`: what is being made in `.aiverse-cache/material-publications`: `begin`, `recipe`, `candidate`, `assets`,
  `begin_exposure`, `finish`; `inspect`, `quarantined`, `recipe_of`; `finalize`, `quarantine`, `restore`, `rollback_preview`, `rollback`, `restore_record`.
- `apps/editor/fledge/text_scan.fdg`: which text files of a project name something, and what was not looked at.
- `apps/editor/fledge/publications.fdg`: the folders, the lock and the hashes that this journal and `texture_journal.fdg` share; taken out of the latter.
- Folders and files on the disk are the same as before. No new functions for C++; the old headers stay until `StudioSession.cpp`,
  `StudioAssetCatalog.cpp` and `StudioBuildingMaterialPublish.h` are Fledge.

| Check, x86-64 Linux | Result |
| --- | --- |
| Old header beside Fledge, the same random materials, half written journals, links, changed files; answers and all files after each call | 6,000 projects, 0 differ but for the texts below |
| Journal of textures again after the shared part was taken out of it | 1,800 projects, 0 differ but for the text for an unsafe folder |
| `fledge test` of the modules | 32 passed |
| Limits of the scan of texts (40,000 entries, 6,000 files, 128 MB), locks between two programs, power cuts, CTest, a full build, speed, Windows, macOS, web | not run |

Differences that are meant:

- A broken JSON file is named in the error without the path of the project.
- An unsafe folder of what was put aside and a failed write have the texts of `publications.fdg` and of the file system.
- The scan reads `.fdg` files too: games are written in Fledge now.

Next: references between assets (`StudioAssetReferences.h`), then their transfers (`StudioAssetTransfers.cpp`).
