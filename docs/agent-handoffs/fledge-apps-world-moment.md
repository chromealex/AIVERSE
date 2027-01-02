# World systems in match rewind

Implementation e001429a96.

Base 790e57135a. Progress 31.3% switched, 55.8% written.
Simulation.h SimSnapshot keeps the whole World. The Fledge snapshot
missed world_saves.Part payloads outside crossing, first observed in
physis.atmosphere after a planet bank rewind. persistent_ecs records the
IDs during registration. match_run snapshots their union with project
schemas in save order without changing project membership or disk layout.

world_moment_test passed 1/1 fixed and 1/1 float in memory. A match with
heat, ground and weather returned identical save bytes on ordinary and
shared rewind and after replay. The original two process_banks_test cases
also passed in each mode. Native checks deferred to the build window.
Next verify bank rejection after an actual terrain edit.
