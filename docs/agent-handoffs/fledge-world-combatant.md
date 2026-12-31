# Combatant commands in actor matches

Source audit bf2ab84142. Base with bot_config and bot_navigation 2877d522a7.
Code 35c7de5000, tests ba821eb880. Shared progress was 31.4% switched and
58.4% written. The integrator owns Ready and manifest entries.

## Coverage

engine/bots/Combatant.h is covered for the standalone host. The production
caller is engine/actor/ActorBots.cpp, via setupBots and thinkBot. Fledge
initializes actor_bots in actor.begin and dispatches ASK_THINK from actor_play.
It uses the same decision path as the external controller. Settings now use
bot_config for keys, presets, integers and numbers. All six presets and the
thirteen overrides map to bot_mind, which also owns state and config checks,
visibility, movement and tactical decisions. The common peer arrays are
filled in slot order without allocating two temporary lists per character.

game/actor_bots.fdg exposes combatant_config, valid_config, valid_state,
eye, center and combatant_command. Pass an explicit Memory, an optional
objective and a room index (-1 for no mesh). The external caller owns
submission, sequence and persistence. Invalid authored routes are rejected
before thinking. bot_navigation prepares their points and cover, and supplies
bounded movement and standing sweeps. Existing actor rooms supply mesh
queries and connected-component patrol. Invalid weapon indices select the
first weapon as in ActorConfig.cpp. Shared matches consult the grid result.

An actor bot's input crosses the same Q16 boundary as ActorMotor.cpp.
Only commands accepted by actor.are_keys update the internal memory.
The standalone controller returns the raw command before host-only actions,
as the C++ controller does. The C++ header is still required by ActorBots,
Persistence, the bot library example and native tests. This stage does not
replace the separately configurable C++ NavMesh.h builder.

## Verification

- Ran the existing native nemi_library_combatant_bot_tests three times.
  All passed, including visibility, safety and 300 continuation ticks after
  restore. Warm runs took 0.56 s.
- Interpreted tests/fledge/modules/combatant_test.fdg with pinned 7e23e18aa9
  passed 5/5 plus the added mesh case 1/1 separately in deterministic and
  float. Cases cover settings, invalid and repeated commands, hidden enemies,
  friendly fire, reload, blindness, prone stance, range, zone, wall detour,
  mesh objective and patrol, host input, replayable memory and disk restore.
- Real C++ headless with the final test's actor rules and map, seed 1,
  workers 0, max-seconds 1, ended at tick 60 without a winner. Checksums
  18222969690921764604 (two deterministic builds) and 9561466764568357126
  (macOS arm64 float) match the Fledge simulation. Preserve object member
  order when reproducing this test. Appending bots instead of inserting it
  first changed the native content hash. After correcting that fixture,
  float still differed. Comparing the tick-60 archives localized it to the
  bot sequence (60 versus 54) plus the checksum. Near one turn, float yaw
  can round to 65536. Native decode rejected it before saving the decision.
  The accepted-input check closed this difference.
- Timed actor_bots.think directly on the same three-person host under the
  interpreter. Eleven batches of 500 calls reset memory before each batch
  and advanced the tick without moving the actors. Median per decision
  was 25.914 us before and 25.954 us after (+0.15%, within sample spread).
  This is an interpreter comparison, not a Release speed claim. A production
  Release timing belongs to the integrated headless build.
- git diff --check passed. No generated libraries changed.

## Shared replay follow-up

Integration exposed a missing result owner with code 35c7de5000.
actor_match_record.fdg supplies a SharedMatch for collision proxies without
installing GameCore or its host systems. The actor controller called
game_core.result on that incomplete grid, which accessed an absent systems
registration at pairs.fdg:12. Reproduced with the original actor_matches.txt
and actor_match_record.fdg, unchanged throughout.

Fix 54319befbd keeps the actor result check and consults the grid only when
core.grid is enabled. The added test exercises both a proxy replay with
no systems and a grid with a frozen winner. The command
`fledge test --filter 'matches go as in C++' actor_match_test.fdg` then
matched all 32 native matches and 2,147 ticks. The full combatant filter
passed 7/7 in each mode with fledge test. Shared progress remained
31.4% switched and 58.4% written.
