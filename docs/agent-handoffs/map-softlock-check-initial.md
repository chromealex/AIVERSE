# map-softlock-check — stage 1: proof, map adapter, operations

Owner: agents. Branch: claude/project-thread-45ojb6.

Architecture: `engine/playtest/SoftlockCheck.*` is a neutral search over cells, gates, one-way links and actions;
`engine/game/SoftlockMap.*` reads a freshly set up GameCore match (MapGrid, structures, triggers, map block `softlock`) and never
steps it. Puzzles reach the solvers of `puzzle-solvers` through `aiverselib/mechanics/PuzzleVerdict.h`, wired by the hosts, so
engine/ does not include libraries/. Consumers: `map_softlock_check`, `playtest_run`, `aiverse_headless --softlock`, Studio panel
Playtest, `demos/softlock`.

Results so far (Linux, Release, gcc):
- softlock_check_test: 20000 random maps against an independent cell-level search, PASS; about one million further seeds, PASS.
- softlock_map_test: PASS, the reported dead end and the reported solution are walked in the running game.
- softlock_demo_test: PASS.
- softlock_mcp.py (MCP and headless): PASS.
- twin catalogue, numeric mode, layers, genre registry, skills catalogue: OK.

Failures found on the way and fixed: reductions that skipped a spendable key, standing in a closing gate, links that land on a
gate; all found by the random comparison.

Next: web demo frames, devlog, manifest evidence, landing.
