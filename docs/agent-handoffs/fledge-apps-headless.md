# Fledge, apps: stage 128, an editor with no window

- `apps/editor/fledge/workspace.fdg` is the state of `core/Workspace`: the open project, the open map, what a window must redraw, the log of
  actions. The game's rules, scripts, runs in the background and the rest of the engine come as functions (`Host`, `Game`).
- `file_host.fdg` and `map_host.fdg` answer the operations about files and about the open map, `headless.fdg` calls an operation by its name:
  its needs, questions and steps, as `core/FledgeOps.cpp` does. `op_groups.fdg` is the list of groups, for the C++ and for it.
- An answer that is not written yet comes as an error of `Host.other`; about 90 kinds are left, listed in "Next step".
- No C++ calls these files: they take the place of `Workspace`, `FledgeOps.cpp` and `MapOps.cpp` when the window moves.

Compared with the C++ (kept outside of the tree), each over a copy of one of the 36 templates: about 30,000 random calls, 171 operations beside
the 28 of maps and things. After every call the answer, the log, the changes, the revision, the steps of history, the document, the manifest,
the rules and every file were equal. One difference: a region whose letter is half of a letter that is not ASCII stands last among the names
of regions, not first. A call that needs an answer not written yet ended its case, so those operations are compared up to there only.

`fledge test` of `headless.fdg` with what it uses: 162 passed. Not run: Studio, a build of the whole, macOS, Windows.

Next step: the checks of a map (`map_validate`), then the answers by size of use: `game.part` with `game.put`, `geometry.scene`, `ground.*`,
`material.*`, `shader.*`, `texture.*`, `road.*`, `planet.*`, `worlds.*`, `time.*`.
