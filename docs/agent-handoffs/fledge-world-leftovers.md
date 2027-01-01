# What was left of engine/game, first part, in Fledge

Branch `claude/project-thread-1rl4ex`, into `claude/project-thread-85kgdi`. Not connected to C++; what replaces what: "Ready" in
[docs/fledge/world.md](../fledge/world.md).

New in `engine/fledge/`:

- `game/playtest.fdg`: bots play a match and the report says where they were stuck, idle or dead, with pictures;
- `game/mechanic_trial.fdg`: the trial of a composed mechanic (an effect and what triggers it) in a match of its own; `mechanic_plan.fdg` gives it the plan;
- `block_walks.fdg`: ways and places to appear in a world of blocks;
- `game/deformation_motion.fdg`: bent bodies that physics carries, with the three layouts of a save;
- `game/match_host.fdg`: variables that a setup adds to a map, whether a game has scripts, whether the built-in computer player is needed;
- `change_journal.fdg`: which entities had a component changed since the last look.

Compared with the C++ of before the move (Linux container, x64):

- playtests of `skirmish` (valley, seed 3, 40 s) and `borderrush` (five_lands, seed 5, 70 s): the report but for paths of pictures, the pictures and the
  checksum are the same;
- trials: 61 of 61 mechanics the same (all 60 pairs of effect and trigger, one with two parts);
- blocks: 600 ways and 600 places in three random worlds the same;
- 20 seconds of the first map of each template with a grid, a checksum every 20th step: the same, but for those below.

Not the same: `planets` (big_planet) from step 20 on, reason not known yet. `boss_arena`, `extraction`, `perk_arena`, `scripted` have rules in Lua, which the
comparison leaves out in Fledge, so theirs say nothing. No old log for the `fps_*` and `racing` templates (the headless program of the old build does not start them).

By unit tests alone: `deformation_motion`, `match_host`, `change_journal`. NOT RUN: a playtest with repeats of a jam or with errors in scripts, float mode, Metal,
WebAssembly, MSVC, macOS, iOS, Android, `check_feature.py`.

Next: scenes of cameras, sight and map noise on the GPU, native modules of a game, the last readers of World and Simulation; the `disabled/` variants of
`engine/game` go together with the switches of the build.
