# Box3D in Fledge, stage 3: snapshots, recordings, the player, the hash of a world

Package `packages/box3d` of the Fledge repository, branch `claude/box3d-package`, commit `1fc1e039`. No pull request for the package yet, nothing in the
engine calls it, `third_party/box3d` is untouched. Branch here: `claude/project-thread-qehr4v`, lands in `claude/project-thread-85kgdi`.
With this the whole of Box3D is written in Fledge.

New modules:

- `snapshots.fdg`: `save_world(world, store) -> [u8]` and `load_world(world, bytes, store) -> str?` (the text of a fault, or none). `store` keeps hulls, meshes,
  height fields and compounds once each: `types.new_geometry_store()`. User data, callbacks and the count of workers are the program's and are not saved,
  nor are the events of the last step.
- `recordings.fdg`: every call that changes a world, every query with all it found, and the hash after each step. `worlds.world_start_recording`,
  `world_stop_recording`, `recordings.recording_get_data`, `recordings.hash_world_state`.
- `replays.fdg`: `create_player(data, workers) -> Player!`, step, sub-step, restart, seek with keyframes, body list, queries of a frame and their drawing.

All signatures are in the project file `fledge-box3d/names.txt`.

Checked, C library without FMA, one thread:

- Hash of the world equal to `b3HashWorldState` after every step of the runs below that are compared with C.
- Save and load every 7 steps goes on with the same bits as C without it: 29 scenes with random calls, 373 runs of 150 to 300 steps.
- Recorded and played again: 29 scenes, 116 runs of 120 steps with recording from the start and 58 runs of 150 steps with a second
  recording begun in the middle. After every
  frame the whole saved world is compared byte by byte, not only the hash; then seven seeks, a restart by sub-steps, and seeks with few keyframes.
- Without callbacks, 116 runs: the same, and `validate_replay` says yes; 40 cut and 16 changed copies of each recording give an error and never stop the program.
- Again after these changes: 24 kinds of single functions with 2000 cases, 29 plain scenes with 300 steps, 87 runs against the SSE build. All equal.

Not like the original:

- The bytes of recordings and snapshots are of our own form (`reflect` of Fledge, with an id of the layout): a file of the C library cannot be read, nor the
  other way. A file is for one version of the package.
- The original does not record `b3Shape_EnableMeshPairs`, so its replay goes another way after that call. Here it is recorded.
- A recording made with a pre-solve or custom filter function needs the same functions set on `player_get_world` before the first step. Same in the original.

Known limits: in the scene of wheels some random calls blow the original up (it says "unstable", then hangs or crashes). Six such seeds were looked at: five are
equal up to the first number that is not a number, the sixth breaks in the first step. After that point the Fledge version can
stop with an index error or not come back.
Changed bytes inside the body of a recording (after the first 16) were not tried, only cuts.

Speed, one run of 600 steps while a compiler was running beside it, ms, C scalar / C with SSE / Fledge: grid mesh 40 / 45 / 116, wave mesh 69 / 36 / 138,
120 bodies on a plate 304 / 212 / 621. Tuning comes last. The drawing of a player's queries was not compared with C.

Needs a mended compiler: `reflect` and JSON of structs with vectors, pull request 145 of chromealex/fledge. Without it `snapshots.fdg`, `recordings.fdg` and
`replays.fdg` do not compile. Commit daf7494932, which the engine uses now, does not have it.

Next: tests inside the package, `box3d.fdg`, clean `fledge lint`, macOS and Windows by the checks of the Fledge repository, then its pull request.
