# Fledge port, area sim: items, elements, promises, squads

Date: 2026-12-29. Branch: `claude/project-thread-gwrynk`, stages go into `claude/project-thread-85kgdi`. After fledge-sim-sports.md.

## Done

- `items.fdg` has affixes by chance, crafting, sockets, sums, the migration of old items, elements and their reactions; `oaths.fdg` promises and how they
  end; `squads.fdg` the choice of an objective, roles in a squad and formations. The C++ sides are `engine/mechanics/fledge/Items` and `Squads`;
  `ItemAffixes.h`, `Oath.h`, `ObjectivePolicy.h` and `SquadRoles.h` keep their names, types and functions.
- The helpers `rollValue`, `eligibleAffixes`, `pickWeighted`, `countAffixes`, `sortAffixes`, `oathConflicts` and `formationGoal`, which only these
  headers called, are functions of the Fledge files now.
- `oaths.fdg` reads the structs of C++ where they lie, in words of 32 bits. `engine/fledge/SmallRows.h` has rows on the stack for calls that take
  tens of nanoseconds; use it where `CallRows` costs too much.

## Checked

- Old and new C++ side by side on random and spoiled input: 685,000 lines equal, 109,000 more after the changes for speed. `tests/fledge/items.cpp` has the
  digests of the C++, the same with gcc and clang.
- Times: `docs/fledge/sim.md`. Slower by 10 to 150 ns: calls that only fill rows from maps of C++. That ends when the items themselves are in Fledge.
- On Linux with gcc in the engine: `fledge_items`, `library_policy_mechanics`, `library_oath`, `library_oath_inventory`, `fledge_face_shapes` passed.
## Not run

Metal, WebAssembly, MSVC, macOS, iOS, Android and the whole suite.

## Next

Weapons and bots: fledge-sim-weapons.md.
