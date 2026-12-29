# Planet forest policy and natural fall recipes

Implementation d91d3ffd14.

Base `790e57135a` on `codex/nemi-dec29-port`. The latest integration
measurement with `python3 tools/fledge/progress.py` was 31.3% switched
and 55.8% written.

Compared `effectivePlanetForestDocument` and `parsePlanetForestConfig` in
`libraries/include/nemilib/world/WorldProcessesPlanetForestPipeline.h`
with `engine/fledge/game/process_forest_config.fdg`. Call
`parse(effective(config,map_),map_)?` for a selected forest. Map presence
replaces the full document. Defaults, scalar bounds, species order, strict
shape keys, ARBOR exclusivity and first flora scale per body follow C++.

For `PlanetArborCollision.h`, `world_papers.tree` reads authored profiles
lazily as in `WorldFiles.cpp`. The three structural dimensions per preset
come from `TerraWeaveTreePresets.h`. Keep them synchronized with that table.
`TerraWeaveArbor.h` calls the same `trees.recipe_size` as this port.
The first branch of `trees.recipe` always starts on the origin, goes
straight up to that height and tapers from the recipe's trunk radius.
No leaf or branch allocations are needed for the collision proxy.

`tests/fledge/modules/process_forest_config_test.fdg` passed pinned
`fledge check` and `fledge test --interpret --filter "process forest config"`
in the engine module tree (3/3 fixed and 3/3 with `--feature float`).
The fixture from `tests/world_processes_gamecore_native_test.cpp` uses
one tick to maturity and two to death. Other cases check seed 42 on
oak species 9 (1246 cm by 48 cm radius), overrides and invalid inputs.
No builds or native reruns during the build pause.

Next connect placement and PHYSIS weather binding, then run the module
suite and native fixture comparison after the pause. The client switch
and removal of the native pipeline remain pending.
