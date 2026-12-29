# Optional AI advice in the match ECS

Implementation f45357b596.

Baseline 744ecf96e8. Before integration the progress counter reported 31.3% migrated and 55.5% written.

engine/fledge/game/ai_llm_bridge.fdg follows libraries/include/nemilib/BehaviorLlmBridge.h and BehaviorLlmBridgeEcs.h. ai.llm.bridge version 1 stores the bounded numeric request, phase, cooldown, choice and reply tick. The match checks a fresh thinker revision, a 128-credit ADVICE grant and a project permission callback. Exported requests are detached copies. External transport, authentication and provider execution are outside this module.

The reply handler only accepts player-zero commands for the current tick, one actor and three bounded integer arguments. A zero choice means abstention. It never directly orders gameplay. The FNV-1a identity is the native request correlation value. It is not authentication.

## Checks and limitations

tests/fledge/modules/ai_llm_bridge_test.fdg passed 4/4 in one filtered interpreter run with the pinned compiler. The tests cover the 98-byte envelope, signed facts, sorted options, oversized and corrupted records, detached export, shared command ingress, stale observations, refused disclosure, budget reuse, duplicate replies, cancellation, expiry, abstention and an ECS save/load with a ready reply. A separate little-endian word calculation following HashPrimitives.h and BehaviorLlmBridge.h gave 12049127346106494525 for the test request. No new native binary was built. A compiled native comparison and the float suite remain pending.

CommunityStory.h uses command 0x7ffe, the existing live-edit command in engine/sim/Command.h and game/live_command.fdg. Simulation.cpp and match_run._run_command both process live edits before shared handlers. A matching Gather Lab reply therefore remains pending at this ingress until cancellation or timeout. The regression verifies that priority and a second case using an unoccupied test ID. This change keeps the dispatcher and project ID unchanged. The shipped Gather Lab sets both advisory timeouts to zero.
