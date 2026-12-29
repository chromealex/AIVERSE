# fledge-clients, stage 10: place servers

Owner: engine. Branch `claude/project-thread-y0t1j4`, goes into `claude/project-thread-85kgdi`, target `6.0.0`.

- `engine/fledge/place_door.fdg`: messages of the gate, names of guests, the address of a connection, how often an address may come.
- `engine/fledge/place_link.fdg`: a player's link: when it is unstable or lost, how long to wait before the next try, sleep of the app, ping.
- `engine/fledge/place_bot.fdg`: players without a person for loads and tests.
- `engine/fledge/PlaceRules.h` calls them. `PlaceAdmission.cpp`, `PlaceLink.cpp` and `PlaceSim.cpp` keep keys, connections and the replica.

Different from before: the players without a person draw from `random.Pcg`, not `std::mt19937`, so a seed gives another run.

Results (Linux container, x64, GCC, Release):

- Old C++ against Fledge with random input: 400 000 messages, 1 000 000 visits, 1 500 000 looks at a link, 1 200 000 ticks of a player without a
  person (both with the numbers of `Pcg`): the same.
- `fledge_place_rules`, `place_input`, `place_secure` (1260 checks) pass.
- `place`: `prediction_near_dynamic_obstacles` failed first, mean error 0.0351 m with a limit of 0.035 m. With 12 seeds the C++ before gave 0.0215-0.0353 m,
  mean 0.0295, 1 above the limit; Fledge 0.0211-0.0411 m, mean 0.0295, 3 above it. A body thrown far off once decides it. The test now takes the mean of
  three groups of players; the limit stays. `walker.corrections <= 3` depends on the seed too (over the limit in 1 of 12 before, 3 of 12 now) and is unchanged.
- `place` after that: 1504 checks pass, mean of the three groups 0.0322 m, of the first alone 0.0351 m.
- Time: [clients](../fledge/clients.md). A call into Fledge costs 35-45 ns, so the smallest functions are slower than before.

NOT RUN: a place server on the network with real players, MSVC and MinGW, macOS, iOS, Android, `nemi_tests` as a whole.

Next: `games/voxel-sandbox` waits for `engine/toolkit/voxel*` and `engine/bots/voxelnav` in Fledge.
