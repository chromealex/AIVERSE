# Journal of moves of assets, in Fledge (stage 133)

Branch `claude/project-thread-cysi54`, lands in `claude/project-thread-85kgdi`. Stage after `fledge-apps-journals.md`.

- `apps/editor/fledge/move_journal.fdg`: assets that move, go to the trash or are replaced, with the links to them in documents and models, all or
  nothing over a crash: `open`, `begin`, `apply_links`, `commit`, `recover`; `file_digest` of an asset with its sidecar.
- What it needs from its neighbours: chains of moves `asset_moves.fdg`, links in models `resource_edits.fdg`, safe files and `Disk` `project_journal.fdg`
  (`move` is public there now).
- `.aiverse-cache/studio-move-journal` is the same as before, so a journal that the old Studio left is finished by this one.
- No new functions for C++; `StudioMoveJournal.h` and `StudioAssetFileDigest.h` stay until `StudioAssetTransfers.cpp` is Fledge.

| Check, x86-64 Linux | Result |
| --- | --- |
| Old header beside Fledge, the same random moves, crashes, links and changed files; answers, all files and permissions after each call | 12,000 projects; the last 6,000 all equal; of the first 6,000, 10 came from the comparison itself (a move out of the project), 1 is the difference below |
| `fledge test` of the module | 17 passed |
| Locks between two programs, power cuts, CTest, a full build, speed, Windows, macOS, web | not run |

Difference that is meant: `commit` refuses when `pending.json` is a link; before it read through the link.

Next: publication of materials (`StudioMaterialPublicationJournal.h`), references and transfers of assets.
