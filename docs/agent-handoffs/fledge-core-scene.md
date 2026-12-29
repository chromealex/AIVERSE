# Scenes in Fledge

Branch `claude/project-thread-mg3t7w`, lands in `claude/project-thread-85kgdi`.

- `engine/fledge/scene_owners.fdg`: the scenes of a world on `ecs_world.fdg`, whose entity is whose, replacing, saves.
- `scene_loading.fdg`: lists of scenes read beside the game, `commit` at a tick, taking back when something fails, after a restored state; `Pipeline`
  joins it with the stock. `from_folder` reads files on threads.
- `scene_supplies.fdg`: what scenes need, with pins, leases, budgets and phases; each kind has functions to prepare, publish and retire.
- `scene_stream.fdg`: parts that come and go with those who look (rules in `scene_cells.fdg`).
- `scene_configs.fdg`: unchanging settings of prefabs, several kinds for one entity, reading them, the inspector.
- `scene_colliders.fdg`: ranges of collider numbers and the bridge to streams of collision. `scene_worlds.fdg`: several simulations in one program.
- A function value cannot go to another thread in Fledge. So `prepare` and `read` begin the work and give a function that is asked until the work is over.
- No side in C++ on purpose. The headers stay until their callers are Fledge: `docs/fledge/apps.md`, "Ready, waits for its callers".
- Checked beside the old headers in one program, 6,000 random rounds, 2,111,623 lines of state and calls, 0 differ. A round is up to 160 steps: requests,
  polls with small budgets, readers and workers that are held back, commits, cancels, unloads, saves put back, entities of the host, observers that move; damaged
  lists, workers that throw, publications and prefabs that are refused. Also catalogs with their marks, two kinds of settings, the inspector, ranges, and the
  host of several simulations (`Simulation` and `CollisionStream` were stand-ins there).
- Only by their own tests: `from_folder`, and `scene_owners.state` against its own reader (its bytes were not compared with those of C++).
- The tree of entities is given as three functions: `engine/sim/SceneHierarchy.h` is C++ until `engine/sim` is moved; `scene_tree.fdg` has its rules.
- Not run: the `ecs_scene_*` tests of the tree (they run the old headers), speed, a real frame.
