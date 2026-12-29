# fledge-clients, stage 60: liquids in a match

Owner: tools and demos. Branch `claude/project-thread-y0t1j4`, goes into `claude/project-thread-85kgdi`, target `6.0.0`.

All of it is in `engine/fledge` and has no bridge to C++. The old files stay until their callers are Fledge (`docs/fledge/clients.md`, "Ready").

- `liquid_world.fdg`: one liquid with its particles (`Solver`, was `BasicLiquaSolver`), and volumes, looks, nozzles, drains, floating bodies, zones of particles,
  the way into the waters of NEREID and the trade with a flood as components on `ecs_world.fdg`, their tick and their saves. Old versions of saves are read
  (`liqua.volume` 1-4, `liqua.look` 1-2).
- `liquid_plan.fdg`: a volume of a map: reading and checks (over `liquid_file.fdg`), its entities, the way back to a file, the preview of an editor.
- `water_world.fdg`: bodies of NEREID, probes, contacts and obstacles as components; the flood as a resource, its tick ("nereid.route"), the sample over it, saves.
  The other systems of `engine/world/nereid` belong to the game logic thread and stand on this file.
- `lattice_world.fdg`: lattice boxes with smoke as components (`LiquaLattice.h`, `LiquaLatticeEcs.h`). A match does not make them, in C++ neither.
- `game/liquid_setup.fdg`: "liqua" in a match, the bodies out of "nereidWater", the length of a step, limits and ground from the map.
- `persistent_ecs.older_part`: a module reads saves of its older versions.

Results (Linux container, x64), fixed point, old against new, seed 7:

- 150 random maps with volumes of every kind, NEREID waters and floods (`tools/fledge/compare_match/liquid_maps.py`, 0 to 149): 142 have the same checksum after
  the start and after each of 120 steps, 8 are refused by both with the same words.
- `demos/liqua-pools` (lake, open, pools, slope): the checksum is the same after each of 120 steps.
- Module tests pass; one of `match_setup.fdg` has two checksums of the C++ and goes on alike after a save was read back.

Known: steps on the GPU (`liquid_steps.fdg`) can come in through `Elsewhere` of `liquid_world.tick`; the host of a match has to give it. No thing of a match has the
free place that a floating body needs, as in C++, so `liqua.body` is only for modules that make one.

NOT COMPARED with C++: floating bodies, the lattice boxes, the preview, reading of old versions of saves, `flooded` (only own tests, and the parts below them that
stages of the simulation thread compared). NOT RUN: float mode, speed, macOS, Windows.

The programs of the comparison are in `tools/fledge/compare_match`.

Next (`fledge-clients-to-codex.md`): `TransmuteBody` in a match, then steps over the maps of all games.
