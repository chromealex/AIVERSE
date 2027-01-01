# Fledge, apps: stage 68, online rooms and server settings

- `apps/editor/fledge/online_ops.fdg` holds seven operations: `online_fleet_status`, `online_rooms_get`, `online_rooms_set`,
  `online_project_get`, `online_project_set`, `online_server_config_get`, `online_server_config_set`. `OnlineOps.cpp` is only the host: the
  client of the lobby and the check of a project by the real rules of the engine.
- New asks of `ops.fdg`: `json` (a document inside of the project: is it there, its size, its text), `operation` (the answer of another
  operation), `online`. New steps: `publish` (several files at once, with a lock through a folder beside and a rename) and `remove`.

Compared outside of the tree with the C++ from before on copies of two games: 4200 random calls give the same answers, refusals and files.
The comparison found one mistake, fixed: a fraction given for a whole number is cut toward zero, not down.

Times: a small call takes 0.01 to 0.06 ms more than before (`online_project_get` 0.02 and 0.06 ms), because its answer goes through JSON text.
`online_project_set` takes 60 ms in both, it writes files safely.

Numbers like `1e2` were refused by the C++ and are read now.

`tests/fledge/editor_ops.cpp` checks the steps of these operations; built by hand, it passes.

Not run: `tests/online_mcp.py`, a real lobby server, Windows, macOS.
