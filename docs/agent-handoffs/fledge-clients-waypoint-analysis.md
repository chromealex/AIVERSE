# Waypoint forecast and reflection state · 2026-12-30

Implementation `d24b17c087`. Base `ca7c7ddd5c`. Last integration measurement from
`python3 tools/fledge/progress.py` was 31.3% switched and 55.5% written.

Compared RouteAnalysis.h and WaypointModule.cpp under
`examples/native/universal_ai/native` with BehaviorPredictionEcs.h and
BehaviorCounterfactualEcs.h. `engine/fledge/game/waypoint_analysis.fdg`
owns the two version 1 components, delegates computation to forecast.fdg
and consumes 128 and 512 credits via mind_turns. The waypoint installer
checks actor, lane, passability, group permission, accepted move and idle
arrival. A receipt records a pending decision. A later idle observation
records the actual outcome. Timeout clears the decision without a reward.
The four successes in five trials prior changes only for the same action.

A temporary C++ probe registered the two native components on entity 0
and hashed the registry after each operation. For action 1 at tick 3,
revision 1, cost 1, caution 500 and scenarios (800,1001), (200,-499),
the five checksums were as follows.

| State | Native and Fledge |
| --- | --- |
| Empty history | 0244de8b70f66e83 |
| Prediction | 6ca5b53d11b92ffc |
| Accepted receipt 1 | d9dcc9dc44ddd532 |
| Success at tick 7 | 963b3c867ba8d24b |
| Summary at observed revision 2 | e8a184f50257c1a9 |

The probe used forecastAiActions, beginAiReflection, finishAiReflection
and summarizeAiReflection. The direct Fledge test also restores the pending
decision, expires it at tick 603, checks the effect of a failure on the
same action and rejects stale observations and insufficient budgets.
Direct filtered tests in `tests/fledge/modules/waypoint_analysis_test.fdg`
passed 3/3 in fixed point and 3/3 in float. See
`fledge-world-waypoint-analysis.md` for whole-project checks.
No CMake changes or full build in this component stage.
