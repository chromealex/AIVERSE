# Ashley and Bishop controller execution

Implementation 41d30d7ec5.

Base `5e2951fd23`. Before landing, 31.3% switched and 56.0% written.

Compared `games/bunker-wars/native/bw-ai/BwAIBots.cpp`, the scan and task layout in `BwAI.h`, the send behavior in `BwAIWorld.cpp` and the game package exports in `nemi_bunker_wars_fdg.fdg`. The module `engine/fledge/game/bw_ai_bots.fdg` calls the original Ashley and Bishop Fledge planners on the match's numeric type. It owns time progression, availability, point lookup by entity generation, task assembly, damage checks and dispatch. The callback name `send` collided with the language primitive during check. The host now supplies `send_units`, `send_percent` and `upgrade`.

Use `scratch()` once per controller and replace it on reset or load. Bishop's derived scans, clusters and reservations stay out of saves. Keep point entities in battle order. A successful send must update remaining units in the current battle so later tasks see the new availability. The world and command hookup is separate.

Pinned Fledge check and filtered interpreter tests passed with temporary imports of battle, ashley and bishop. The links were removed. The filter `bw bots` in `tests/fledge/modules/bw_ai_bots_test.fdg` passed 4/4 fixed and 4/4 float. The tests use two points, genuine game planners and recording callbacks. They check target expiration, build decisions, reservations, human command gating with live tasks, RNG draws, scanning after archive load, attack cancellation, explicitly selected sources and ignored points. No native binary or full match was run.

Next integrate the three host callbacks and derived scratch with update and reset. Verify replay and mid-match cross-loading with C++ after the command path is wired.
