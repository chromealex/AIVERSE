# Shared actor verification and save boundaries

Branch `codex/nemi-kit-check`, base `57c21db0d6`, implementation `6a1bf1e97e`. Plan `docs/fledge/world.md`, manifest `docs/features/fledge-world.json`. Last shared progress reading 31.3% switched and 58.4% written.

## Scope

`engine/fledge/headless_options.fdg` now owns actor mode refusal, timing of the optional two post-step actions, the 30-second collision wait threshold and result text. These functions are used by `engine/fledge/game/headless_actor.fdg` and the four exports at the end of `engine/fledge/nemi_game_fdg.fdg`. The latter already imports headless_options. A compiler probe confirmed that a use declaration after a function is invalid.

`apps/headless/ActorRunner.h` keeps native project factories, Simulation instances, content reader, wall clock, sleeping, save I/O, snapshot rollback and comparison of native checksums. The host copies at most three boundaries before stepping, since reentry into the library can release a returned array. No new Fledge export call occurs on a successful ordinary tick.

The first opportunity for an action is the first completed step after a load. An action beyond the interval is ignored. Verification precedes saving when the two times coincide. Winning early suppresses later actions, while an action on the winning step still fires. Durations use the actor's 64-bit products. The separate grid verification policy is unchanged.

## Checks

Pin `7e23e18aa9` checked both game/headless_actor.fdg and nemi_game_fdg.fdg. Compiled the four added exports together as a temporary static library on the build volume. No generated files in this commit. Integration needs regenerated nemi_game_fdg for both numeric modes.

`tests/fledge/modules/actor_timeline_test.fdg` passed 2/2 per mode including a direct model of the previous C++ loop over 1,920 combinations of loaded tick, save and verification times, flags and stopping tick. It also checks zero duration, large products, unsupported modes, the exact timeout boundary and unsigned output. The actor filter of headless_actor_test passed 11/11 per mode.

Linked two temporary arm64 native hosts with the original and updated ActorRunner against the same engine libraries. On a packed streaming PHYSIS storm map, seven paired runs matched on exit status, output excluding elapsed milliseconds and exact save bytes. Covered zero duration, immediate actions, separate and coincident actions, loading with past deadlines, an already completed interval and deadlines after the end. Checksums at ticks 0, 20 and 60 were 9885171093334381393, 5607024993575066650 and 10450852887093636404. Save lengths were 3,841 bytes on the first step and 12,145 bytes for the later cases.

## Timing

Ran 48 alternating old/new/new/old fixed Fledge CLI calls in one process. Used the no-block map in actor_nature_test, seed 1, 20 ticks, save and verification both at second zero with three continuation ticks. All returned success. The first four were warmups. Median complete CLI time fell from 471.5 to 470 microseconds, ranges 449–683 and 454–629. This short sample does not demonstrate a speedup.

Next regenerate and verify the combined library in the integrated tree before landing the native target. No native file removal or whole-file Ready claim.
