# fledge-clients, stage 31: lobby, loading of a map, page of the evolve-forest example

Owner: engine. Branch `claude/project-thread-y0t1j4`, goes into `claude/project-thread-85kgdi`, target `6.0.0`.

- `lobby.fdg`: `net.txt`, clocks, rows of queues, rooms and seats, who may start. `apps/client/Lobby.cpp` translates the keys and sends.
- `load_plan.fdg`: which models a map needs before its first picture, which come later, the nearest first. `ClientLoading.cpp` loads them.
- `ecology_page.fdg`: the picture of `nemi_evolve_forest_demo --svg`.
- The rest of `examples/world` and of `apps/client` ties Simulation, World, GameView, Renderer3D, NetClient and RmlUi together and
  waits for these.

Results (Linux container, x64): `fledge_client_lobby` holds the C++ of before and compares 27 500 random cases with it, all the same. It ran
against a library of these modules alone. The changed sources pass the compiler (syntax only).

NOT RUN: an online match and a streamed map in the built client, web, macOS, Windows.

Next: programs in `tools`, which this branch takes over from the Studio branch (all but `tools/fledge`).
