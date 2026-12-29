# Files of a project, a group of players and dictation for Studio, in Fledge

Branch `claude/project-thread-mg3t7w`, lands in `claude/project-thread-85kgdi`. Stage after `fledge-apps-building-cabins.md`.

- `apps/editor/fledge/project_lists.fdg`: files of the content, texts that name an asset and where, who still names something that is to be repaired,
  whether files that a preview read have changed, the first fault of the assets of a model.
- `place_group.fdg`: the server with two players that Studio starts beside itself: its folder of orders, joining, reconnecting, a bad network, the end.
- `field_dictation.fdg`: words said into a text field, on the same microphone as the panels (`panel_seats.fdg`).
- No new functions for C++: the old headers stay until their callers are Fledge (`docs/fledge/apps.md`, "Ready, waits for its callers").

| Check, x86-64 Linux | Result |
| --- | --- |
| `fledge test` of the three modules | passed |
| Old headers beside Fledge in one program, the same random projects with links, folders and files: lists, texts, scan | 3,300 projects, 0 differ |
| The same: files that change while a preview reads | 99,000 steps, 0 differ |
| The same: the group, with orders and answers as real files | 270,000 steps, 0 differ |
| The limits of the lists (thousands of files), dictation and the audit beside the old ones | not compared |
| CTest, a real player, a real microphone, speed, other compilers, Windows, macOS, web | not run |

Differences that are meant: folders are read by name, so what a limit cuts off no longer depends on the system; files of Fledge (`.fdg`) are texts that
may name an asset too; a group removes its folder only if nothing foreign is left in it, as before, and refuses an order while the last one is
being written.

Next: the rest of `apps/studio-native` that needs neither a renderer nor the C++ `Simulation`.
