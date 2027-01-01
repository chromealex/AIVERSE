# fledge-clients, stage 23: the load tool of the city server

Owner: engine. Branch `claude/project-thread-y0t1j4`, goes into `claude/project-thread-85kgdi`, target `6.0.0`.

- `city_load.fdg`: how the players without a person move and shoot, the mean and the worst times of steps, the lines that `nemi_city load`,
  `serve` and `bots` print. `CityLoad.h` calls it from `apps/city/main.cpp`.

Results (Linux container, x64): `fledge_city_load` runs 120 of these players for a minute beside the old rule, each step the same,
and checks the lines. `nemi_city load` with 12 players for 8 s on a changed copy of `examples/genres/rts/action-rpg`, old and new program: the same
traffic, snapshots, entities and events; only measured times and memory differ. The examples have no map with places for many players.

Still C++ in `apps/city`: the server and client objects of the engine, sockets, files, options.
