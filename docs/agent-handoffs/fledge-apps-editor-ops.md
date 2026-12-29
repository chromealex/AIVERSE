# Fledge, apps: stage 64, operations of the editor in Fledge

- `apps/editor/fledge/ops.fdg` is the frame for operations of MCP and Studio that are written in Fledge as a whole: name, description, schema,
  checks of the parameters and the answer. An operation answers with one step (run a script, call another operation, save a part of `game.json`,
  give a result), and `apps/editor/core/FledgeOps.cpp` makes it. A new group is a module `<group>_ops.fdg` with `table()`, a line in `_ops` of
  `nemi_editor_fdg.fdg` and `registerFledgeOps(ws, "<group>")`.
- 43 operations moved: packages, Studio plugins and engine skills (17), cloud builds (13), import of projects (5), fog of war (4), haptics (4).
- `tools/skills/audit.py` and `tools/agents/capability_inventory.py` find operations in `*_ops.fdg` too.
- Names and descriptions of the fog presets moved from `engine/view/FogStyle.h` to `fog_ops.fdg`; nothing else read them.
- `decimal` of `engine/fledge/amounts.fdg` takes 4 digits.

Compared outside of the tree with the C++ from before: 43000 random calls, with a project and without, give the same answers, refusals,
command lines, notes and saved settings. Two differences are wanted: schemas of the fog operations have no `"type": "object"` of their own
(`tools/list` adds it, as for the others), and a whole number may be written as `1e3`.

Times: a call of these operations takes 2 to 5 microseconds more than before, because parameters and answers go through JSON text;
`haptics_set` 12 and 20, `haptics_get` 83 and 100. The scripts and the saving that they start take milliseconds. `skill_read` takes 0.9 ms,
before 1.4 ms.

Not run: the full build, `tests/haptics_mcp.py`, `nemimcp`, the Studio application, Windows, macOS.
