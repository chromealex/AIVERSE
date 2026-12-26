---
name: aiverse-softlock-check
description: Prove that the player of an AIVERSE map cannot get stuck, or get the exact steps into the dead end, the closed gates and what is missing there. Use after any change of doors, keys, triggers, one-way drops, traps, puzzles or walls.
---

# Softlock check

Reference: `docs/softlock-check.md`. Code: `engine/playtest/SoftlockCheck.h` (search), `engine/game/SoftlockMap.h` (map and triggers to rules). No library target to link; it ships in `aiverse_game`.

1. Open the game and the map, then call `map_softlock_check {}`. Without an editor: `aiverse_headless --project <game> --map maps/x.json --softlock out/` (exit code 0 safe, 1 stuck, 2 no verdict). `playtest_run` adds the same verdict to its report.
2. Read `status`. `safe` with `proof: true` is a proof. `safe` with `proof: false` is not: read `notModelled` and describe those rules in the map block `softlock` (step 4).
3. `stuck`: `findings[0].steps` is the shortest way into the dead end, `area` where the player is then, `closedGates` what is shut, `missing` which trigger waits for what. Look at the frame. Repair the map, not the check: a way back, a lever on the trapped side, the key before the trap, or a trap that waits for the key. `no-goal`: the goal cannot be reached at all; `neverUsed` lists the triggers nobody can ever fire.
4. Doors, keys, teleports and puzzles that live in Lua or C++ are invisible to the check. Describe them in the map: `"softlock": {"goals": [...], "gates": [...], "links": [...], "actions": [...]}`. Puzzles (`{"type": "sokoban", ...}`) go through the real solvers of `puzzle-solvers`.
5. Run the check again after the repair and once more after every later change of the map. Report the status, `proof` and `notModelled`, never only "safe".

Rules: the check never plays and never changes the game; fights are assumed won, time is assumed waitable, both are listed in `assumptions`. `budget-exceeded` is no verdict: raise `budget` or split the map. Do not add a second reachability search for maps.
