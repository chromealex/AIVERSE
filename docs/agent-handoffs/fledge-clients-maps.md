# fledge-clients, stage 35: maps from a seed

Owner: engine. Branch `claude/project-thread-y0t1j4`, goes into `claude/project-thread-85kgdi`, target `6.0.0`.

- `map_request.fdg`: ready sets, requests, their settings, what a map gets before a match. `map_build.fdg`: flat maps. `city_build.fdg`,
  `planet_build.fdg`: cities and worlds. `map_maker.fdg`: one door to all of them.
- Gone: `GenCity.cpp`, `GenContent.cpp`, `GenWorld.cpp`, `GenTerrain.cpp`, `GenPlanet.cpp`, `GenInternal.h`, `GenFledge.h`. `MapGen.cpp` hands over the
  documents and answers about `game::MapGrid` and a started match.
- The GPU twins (`GpuGen.h`) and what they are compared with (`GenNoise`, `GenDistance.h`) are as they were.

Results (Linux container, x64): 20 000 random requests give the same as the C++ before, no difference; `fledge_map_make`, `fledge_map_fill` pass;
`fledge_map_requests` has a digest that both gave. 5000 requests: 19.1 s, before 20.3 s.

NOT RUN: `nemi_tests` with this stage, numbers with a point (`Real` = `FloatReal`), web, macOS, Windows, GPU twins.

Next: progression rules and the check for dead ends (written, not yet compared), then the campaign.
