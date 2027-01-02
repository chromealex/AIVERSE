# AI6 map state and orders

Implementation 9b4a7563d2.

Base `81a376e83a` with the environment implementation. Progress before landing was 31.3% switched and 56.0% written.

Compared `BwImpl::ai6` in `games/bunker-wars/native/bw-ai/BwAI.cpp`, `updateMapState` and `think` in `BwAIWorld.cpp`, the simulation player roster and the look and think exports in the game's Fledge package. `engine/fledge/game/bw_ai_rank.fdg` calls the original `ranks.look` and `ranks.think`. The update preserves reservations if the point count stays the same and replaces the point-by-seat arrival matrix and times. The decision step uses the roster in simulation order, profile curves, mode scores, freeze ability interval and map 11001 development state. Immediate commands go through the bot host. Synchronized attacks reserve units with the original signed 32-bit batch id.

The initial check caught an unrelated environment field access. The environment owner corrected it before the tests. Staged the game modules using `tools.fledge.build_battle.stage_ai_modules`. The pinned interpreter filter `bw rank` in `tests/fledge/modules/bw_ai_rank_test.fdg` passed 4/4 fixed and 4/4 float. A three-garrison match checks incoming units and times, reservation resizing, immediate send limits, strategy alternation, development timeout, two deferred sources sharing a signed batch and an upgrade under hill rules. The command submission callback records the order and returns a test execution tick.

No native replay was run. Next integrate the worker and action detector with the update loop, then verify timing and save continuation against the C++ controller.
