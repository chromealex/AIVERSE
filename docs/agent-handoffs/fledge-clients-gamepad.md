# fledge-clients, stage 14: the gamepad that plays like a mouse

Owner: engine. Branch `claude/project-thread-y0t1j4`, goes into `claude/project-thread-85kgdi`, target `6.0.0`.

- `engine/fledge/pad_cursor.fdg`: dead zones, the cursor, flicks and holding on to things, buttons, pairs of buttons, pan and zoom.
- `apps/client/ClientGamepad.cpp` keeps the settings of `game.json` and turns what Fledge says into events and actions.
- `platform::applyDeadZone` stays in C++ for its other callers.

Results (Linux container, x64):

- 600 settings by chance, 360 000 frames: the same cursor, events, actions, pan and zoom bit by bit (`fledge_pad_cursor` keeps the sum).
- The three gamepad tests of `tests/tests_clientkit.inc` (29 checks), compiled by themselves, pass.
- `fledge_pad_cursor` passes in the full build, and `nemi_client` links. So do `fledge_hero_duel`, `fledge_actor_hands`, `fledge_actor_screen`, `fledge_place_rules` and
  `nemi_battle_tests` (154 checks) with the merged branch.

NOT RUN: a real gamepad, WebAssembly, MSVC and MinGW, macOS, iOS, Android, `nemi_tests` as a whole.
