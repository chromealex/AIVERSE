# fledge-apps, stage 96: sequences of Motion Director

Owner: apps. Branch `claude/project-thread-cysi54`, after docs/agent-handoffs/fledge-apps-buildings.md, target `6.0.0`.

- `apps/editor/fledge/authored.fdg` keeps the state of a source file with history: revision, document, undo and redo. Models can use it too.
- `apps/editor/fledge/motion_ops.fdg` holds motion_list, create, get, set, undo, redo and validate. `MotionDirectorOps.cpp` answers
  `motion.state`, `motion.check` and `motion.blank`; sampling, providers, generation and retargeting stay there, they run the engine.
- The group exists only with `NEMI_MOTION_DIRECTOR`, as before.
- Mistakes no longer start with "modeling: " in these seven operations.

Checks (Linux container, GCC, -O3): 600 random calls of the old and the new server give the same answers but for that prefix;
`tests/fledge/editor_ops.cpp` and `tests/animation/motion_director_ops.py` pass.

Not run: a build with `NEMI_MOTION_DIRECTOR=OFF`, Studio, Windows, macOS, the web.

Next step: the operations of models on `authored.fdg`.
