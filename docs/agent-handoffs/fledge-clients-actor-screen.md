# fledge-clients, stage 11: the screen of the character client

Owner: engine. Branch `claude/project-thread-y0t1j4`, goes into `claude/project-thread-85kgdi`, target `6.0.0`.

- `engine/fledge/actor_screen.fdg`: what stands over the picture (crosshair, weapon in the hands, scope, smoke, flash, small map, feed, hints, result),
  the lines of the panel, the wall of the zone, when a step, a shot or a hit is felt. It gives marks; texts are keys with numbers.
- `engine/fledge/actor_touch.fdg`: which buttons a touch screen shows and where.
- `apps/actor/ScreenView.h` draws the marks and fills in the snapshot. It takes the place of `apps/actor/LastStandingHud.h`.
- Haptics were in Fledge before. The choice of animations in `client.cpp` stays C++: it is ECS and MotionWeave calls.

Different from before: two clouds of smoke at one place cover the view once.

Results (Linux container, x64):

- Old C++ against Fledge, clang, 20 000 states by chance: ImGui gets the same vertices, colours and indices for the screen and the panel, the buttons are
  equal; 1 710 357 pieces of the wall differ by at most 2.4e-7.
- Time: [clients](../fledge/clients.md). The same within what the measurement can tell; the buttons are faster.
- `fledge_actor_screen` and the tests in both `.fdg` files pass.
- `NemiGame` under Xvfb against the client with the old `client.cpp`: seven frames of matches are the same byte for byte. `examples/actor/arena` as it is and
  with three weapons and melee, `examples/actor/last-standing` as it is, with the flight and in a small shrinking zone; with and without touch buttons.
  Shots, the feed, the scope and the result of a match are only in the comparison by chance.
- Seen before and after: a `lastStanding` block in the map, not in the rules, gives a match without the small map, because the client reads only the rules.

NOT RUN: a touch device, WebAssembly, MSVC and MinGW, macOS, iOS, Android, `nemi_tests` as a whole.

Next: input of the character client (names of actions to buttons), then what `apps/headless` and `apps/battle` decide.
