# Lifts and ways of buildings, in Fledge

Branch `claude/project-thread-mg3t7w`, lands in `claude/project-thread-85kgdi`. Stage after `fledge-apps-studio-host.md`.

- `engine/fledge/building_cabins.fdg`: a lift made from the plan of a building or drawn by an author, with the platform that bodies stand on, how far it
  went since somebody asked, its state to save, and the way from room to room with stairs and lifts as a policy allows. It joins `building_lift.fdg`,
  `building_route.fdg` and `building_walk.fdg`, which had the rules.
- With it nothing of `engine/toolkit/Building*.h` and `BridgeGenerator.h` is C++ only: what is left there are types, names and calls of Fledge
  (`house_*.fdg`, `style_file.fdg`, `recipe_file.fdg`, `box_house.fdg`). They wait for their callers (`docs/fledge/apps.md`).
- The lift as an entity of the ECS (`BuildingLiftController::bind`) is not carried over: a world in Fledge keeps the struct itself as a component.

| Check, x86-64 Linux | Result |
| --- | --- |
| `fledge test` of `building_cabins.fdg` | passed |
| Old headers beside Fledge in one program, the same random buildings and orders: lifts, platforms, moves, ways, walkers | 2,400 buildings, up to 400 orders each, 0 differ |
| `drawn` (`initializeAuthored`) beside the old one | not compared, test of the module only; its check is the same Fledge as before |
| CTest, bodies in a real world, speed, other compilers, macOS, web | not run |

Next: lists and scans of the files of a project, dictation, then the rest of `apps/studio-native` that needs no renderer.
