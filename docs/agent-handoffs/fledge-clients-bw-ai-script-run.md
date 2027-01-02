# Bunker Wars scripted openings and trigger execution

Implementation 38d61203d2.

Compared against `games/bunker-wars/native/bw-ai/BwAIScript.cpp`, the world operations in `BwAIWorld.cpp` and reset in `BwAI.cpp`. Base `2ff3621eff` includes the state, parser and profile dependencies. Progress before landing was 31.3% switched and 56.0% written.

`engine/fledge/game/bw_ai_script_run.fdg` uses the existing decision functions from `games/bunker-wars/fledge/script.fdg` with `battle.Battle[num.Num]`. The public calls are `mode`, `gives_up`, `test_attack`, `init_debut`, `debut` and `triggers`. The host supplies ordered point entities, submission, upgrade, cast, reset and percentage movement. Opening sends submit directly, keep the unclamped requested count in pending and claim the OVER tick. Trigger processing updates named clocks before executing the returned actions. The saved fields live in `bw_ai_state.State`. Invalid oversized opening cursors stop playback and inconsistent capture arrays reinitialize both owner lists.

The initial test used unsupported statement blocks in callbacks. Named helpers fixed the syntax. Pinned Fledge check and filtered interpreter tests passed with temporary imports of battle, ranks and script from the game package. `tests/fledge/modules/bw_ai_script_run_test.fdg` passed 3/3 fixed and 3/3 float with filter `bw run`. The tests cover the recording cursor, loss of a point, same-tick order, pending counts, timer and value sharing a name, group activation, an intervening archive round trip, captures, one-shot effects, owner checks, mode, surrender and map 11001. Host callbacks record calls in these tests.

Temporary links were removed. The staging step must provide these three game modules for normal runs. Next wire the callbacks to the bot world and full controller reset, then compare a native game and its Fledge continuation. No native build or match replay was run.
