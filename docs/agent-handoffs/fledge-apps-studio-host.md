# Previews and the window of Studio, in Fledge

Branch `claude/project-thread-mg3t7w`, lands in `claude/project-thread-85kgdi`. Stage after `fledge-apps-studio-markup.md`.

- `apps/editor/fledge/preview_rooms.fdg`: pictures of a map that pages ask for: who asks, which picture is on its way, who may have it, which page a room
  belongs to, what a page of a package was given.
- `studio_host.fdg`: where the view of the scene lies in the window, the frame of a phone over it, files and folders that a name may mean, a package of
  effects brought in by a person, addresses of servers, a press in a window that is not in front, who holds the camera of the scene, calls of plugins,
  effects that fail.
- No new functions for C++: the old headers stay until their callers are Fledge (`docs/fledge/apps.md`, "Ready, waits for its callers").

| Check, x86-64 Linux | Result |
| --- | --- |
| `fledge test` of both modules | passed |
| Old headers beside Fledge in one program, the same random calls: previews | 600,000 steps, 0 differ |
| The same: the window, with real files, folders and links | 600,000 steps, 0 differ |
| `SpectraTransferLease`, `annotate` of the effects, counters of recovery and overflow beside the old ones | not compared |
| CTest, a real window, speed, other compilers, Windows, macOS, web | not run |

Differences that are meant: the names of a folder come sorted (the system gave them in any order), and a folder is shown without a slash at its end.

Still C++ in these headers' neighbours: `studioNetworkArguments` and `studioNetworkPlayer` (they need the open project), `StudioWebAsset.h` (needs the real
path of a file, `fs.real` of chromealex/fledge, PR 120), `StudioPreviewPackagePage.h`.

Next: lists and scans of the files of a project, dictation, then lifts and ways in buildings.
