# Learned waypoint routes

Implementation 8110e8d7b0.

Started at e6a55d4238 after the planner stage c45a859c28. Progress before integration was 31.3% migrated and 55.5% written.

## Owners and checks

engine/fledge/game/waypoint_learning.fdg uses the policy and director components of ai_policy_parts. It validates the sorted two-action vocabulary and model identity as in BehaviorModelBinding.h. A load validator compares the complete model against the immutable setup. The online component follows BehaviorLearningEcs.h. habits decides the action and updates the sorted experience table. On insertion the Fledge adapter moves the separate result and reward columns by receipt, preserving the layout of the native packed rows.

engine/fledge/game/waypoint_module.fdg shares the planning budget with the learned channel. Only a confirmed movement order starts a trial. Only an observed idle outcome for the pending action earns a reward. Ineligible actors can time out. The policy never receives hidden opponent data.

The C++ probe linked the original WaypointModule.cpp and GameCore. It used the five-unit sample map, four configured agents, seed 29, 20 Hz and zero delay. Both variants omit livingWorld and decisionAnalysis. The frozen variant also omits onlineLearning. tests/fledge/modules/waypoint_module_test.fdg saves at tick 60 while the first movement is pending.

| Mode | Tick 1 | Tick 60 | Tick 200 | Tick 600 |
| --- | ---: | ---: | ---: | ---: |
| Fixed frozen | 596203393928899809 | 3796983417872955219 | 11929490986009084253 | 16508495891785709777 |
| Float frozen | 4007550012582641117 | 101579434677359112 | 12086841768103614196 | 11443679784898472836 |
| Fixed online | 7919383924746550696 | 691951118735527448 | 16477875776314550563 | 14205905307293350147 |
| Float online | 13058010635312499400 | 3715318685309254359 | 6524885198092318618 | 6443398215977726606 |

Direct tests with the pinned compiler passed 219/219 in each numeric mode. All sixteen checksums matched. A save containing an altered model was rejected by the pin validator. Next add collective allocation and decision analysis.
