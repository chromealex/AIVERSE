# Journals of the documents of a project and of new textures, in Fledge (stage 132)

Branch `claude/project-thread-cysi54`, lands in `claude/project-thread-85kgdi`. Stage after `fledge-apps-map-layers.md`.

- `apps/editor/fledge/project_journal.fdg`: changes of several documents that all happen or none does, also over a crash or a power cut: which documents
  may change, the plan with every file before and after, `begin`, `publish`, `commit`, `recover`; `apply` and `recover_all` for callers.
- `apps/editor/fledge/texture_journal.fdg`: what is being made in `.aiverse-cache/texture-publications`: `begin`, `evidence`, `finish`, `inspect`,
  `finalize`, `quarantine`, `quarantined`, `restore`, `resume`. Graphs of textures are read by `engine/fledge/texture_graphs.fdg`, linked into the
  library of the editor (package `noise` is in its `fledge.toml` now).
- The folders and files on the disk are the same as before, so a journal that the old editor left is finished by this one.
- No new functions for C++; the old headers stay until their callers are Fledge (`docs/fledge/apps.md`).

`Disk` in `project_journal.fdg` holds what the standard library of the pinned Fledge does not have: the lock of a file and the permissions of a file.
They are `fs.lock` (chromealex/fledge PR 139) and `fs.set_mode` (PR 146). With both in the compiler, `Disk` goes and the two are called directly.

| Check, x86-64 Linux | Result |
| --- | --- |
| Old header beside Fledge, the same random calls, crashes, files, links and permissions changed in between; answers, all files, permissions after each call: documents | 3,600 projects after the last change, 0 differ but for the first item below (36 of them) |
| The same: textures | 7,200 projects, 0 differ but for the text of a failed write (9) |
| `fledge test` of both modules | 7 and 29 passed |
| Locks between two programs, power cuts, CTest, a full build, speed, Windows, macOS, web | not run |

Differences that are meant:

- `publish` after a `publish` that failed checks all documents again; before it went on with the others.
- Paths of changes are those in the project (`maps/a.json`) and are not cleaned: `maps/../game.json` is refused.
- A new document is put in its place by a hard link, or by a rename where the disk has no hard links; Linux used `renameat2` before. That rename may
  replace a file that another program made in the same moment.

Not looked at: a journal that the old editor left on Windows has other permission bits than `fs.info` gives there; it would be refused as changed.

Next: move of assets (`StudioMoveJournal.h`), publication of materials, files of maps in work together.
