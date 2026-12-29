# fledge-clients, stages 12 and 13: the duel of the battle network, controls of the character client

Owner: engine. Branch `claude/project-thread-y0t1j4`, goes into `claude/project-thread-85kgdi`, target `6.0.0`.

- `engine/fledge/hero_duel.fdg`: the rules (walking, shots, hits, coming back, dash, who has won), the map for n players, what a player without a person does.
- `engine/fledge/hero_input.fdg`: the sticks and buttons of a hero in one number, as `engine/net/HeroInput.h` has them. That header stays for the unit
  games and the city; whoever ports `engine/game/DirectControl.h` can use the module and delete the header.
- `engine/fledge/battle_report.fdg`: times and the line of a load run.
- `apps/battle/HeroDuel.h` keeps the entities, gathers them into rows for a tick and writes them back.

- `engine/fledge/actor_hands.fdg`: what a player of a character game does. `apps/actor/client.cpp` gives it the names of the actions that came and the bits
  of those that are held, and takes the buttons, the action and the way of a tick. Bindings stay in InputFlow.

Still C++: `runBattleLoad` (server, clients and the simulated network are C++ classes), `UnitBattle.cpp` (it calls `GameCore`), `main.cpp`.

Results (Linux container, x64):

- Old C++ against Fledge: 80 duels of bots and 80 with commands of any bits, 1200 ticks each, 1 to 8
  players: the same checksum, result, events and places in every tick, the same reports. 5000 lines of load runs are the same text.
- Time: [clients](../fledge/clients.md).
- Controls: 200 000 frames of presses by chance give the buttons, actions and ways of the C++ before.
- `fledge_hero_duel`, `fledge_actor_hands`, `fledge_actor_screen`, `fledge_place_rules`, `nemi_battle_tests` (154 checks, battles over a bad simulated link
  among them), `nemi_place_tests` (1504), `nemi_place_secure_tests` (1260) pass, and the tests in the `.fdg` files.
- `NemiGame` under Xvfb: three matches of the comparison of stage 11 are the same frames byte for byte. With real key and mouse events the client before
  and this one walk, take the second weapon, fire and crouch alike.
- Memory of small calls was mended in the shared branch. Place servers measured again: a call costs 20 to 30 ns, not 35 to 45.

NOT RUN: WebAssembly, MSVC and MinGW, macOS, iOS, Android, `nemi_tests` as a whole, the duel in a build with floating numbers.

Next: what `apps/headless` and the city client decide by themselves.
