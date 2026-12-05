# Universal AI — Waypoint Laboratory (stage 8a)

This project demonstrates three planners sharing the same simulation and
movement owner. Each autonomous agent must actually reach two authored cells.
The original three planner lanes have a fourth learned-policy lane and a blocked cell in each route. The
existing movement/pathfinding system owns all paths, orders and transforms.
No genre branch or second movement solver is introduced.

| Agent | Planner | Definition |
|---|---|---|
| GOAP agent | Cost-based planning | 1 |
| HTN agent | Reactive task decomposition | 2 |
| Behavior Tree agent | Reactive selector | 3 |

The native module is an opt-in example above the engine. Its configuration
is inline in rules.json (one source of truth for this demo). Each placed
actor index, computer seat, planner ID and destination cell is validated
at setup. Human/possessed/off-map/dead units are excluded. The shared
budget grants one planning visit per tick across eligible actors. Actual
arrival plus idle movement advances a persistent two-milestone task
component; hypothetical planner effects and accepted commands do not mark
a waypoint reached. The command adapter calls the existing GameCore command
owner and checks the resulting Orders component. It does not submit
additional external/network inputs from inside simulation ticks. The same
deterministic module runs on every simulation peer.

## Run locally

From the repository root, using the designated build volume:

~~~sh
cmake -S . -B "$BUILD_ROOT/universal-ai/demo" \
  -DCMAKE_BUILD_TYPE=Release \
  -DAIVERSE_CONTENT_DIR="$PWD/examples/native/universal_ai"
cmake --build "$BUILD_ROOT/universal-ai/demo" --target aiverse_client aiverse_headless
~~~

Open this project in Studio built with its native modules (Build → Project
C++ modules). Start the local game and select each of the four agents in
the existing Runtime Inspector; inspect actual planning state, shared grants,
dispatch attempt stamps and observed milestone facts. The example uses
standard shape previews and no new external assets. The game rules contain
the embedded authored graph, not an automatic binding to the Studio
`ai/<name>.json` asset directory.

For acceptance in the normal test build:

~~~sh
cmake --build "$BUILD_ROOT/universal-ai/all-tests" --target aiverse_ecs_ai_waypoints_gamecore_test
ctest --test-dir "$BUILD_ROOT/universal-ai/all-tests" -R '^ecs_ai_waypoints_gamecore_test$' --output-on-failure
~~~

The native test checks the actual movement owner, deterministic peers, binary
save/load and COW rollback, route completion and human-seat refusal. It is
registered but **NOT RUN** as of stage 8a. Isolated task-progress tests passed
GCC, Clang and ASan/UBSan on exact committed sources. No verified screenshots,
web build, actual navigation benchmark, combat/economy/diplomacy bindings or
automatic training capture are claimed. See the stage handoff before use.

## Optional accepted-command demonstrations (stage 11a)

The waypoint module now uses the reusable `BehaviorGameOrders.h` adapter to the existing GameCore order owner. It validates an idle computer-controlled actor, current planning dispatch token, live destination and exact newly queued order. The shared planar adapter also supports visible, live resource-stock targets through the existing Gather command; it does not bypass command filters or implement navigation itself. Other command owners/surfaces must supply their own adapter.

Capture is off in the shipped rules. To opt in for this autonomous lab only, set `authorizeCapture: true` beside `planning` in the native module config and add `"capture": {"capacity": 4096, "labels": [1,2]}` inside `planning`. Both must be present. Samples are pre-command route features with the confirmed action label, not arrival/success labels, player activity or an online learning model. Tick and sorted binding ordinal supply monotonic sample IDs for this exclusive capture owner. The existing persistent capture resource exposes count/capacity in Runtime AI diagnostics; use `writeAiDataset` with the matching offline model outside the sim. Build/run acceptance has not been performed for this stage.

## Frozen policy agent (stage 12b)

The fourth lane runs an actual `AiChannel::Learned` actor through the same shared budget, exact movement command receipt and observed route progression as the three planners. Both currently passable destinations enter its model mask; the route owner still refuses an out-of-order action. No fallback planner impersonates a learned decision. The sample model in `ai-models/waypoints.json` is derived offline from **two authored synthetic examples**, not a captured gameplay run (`training/waypoints.json`, zero weights, 8 epochs, rate 10). The native config embeds the same document and exact canonical hash 11890929224804131958; file changes alone do not activate models. To use a published model, copy `ai_model_get`'s `model` and `modelHash` into `nativeModules[0].config.learnedModel`, stop/restart the match and preserve action vocabulary 1,2. Capture remains opt-in and excludes learned-agent predictions from teacher samples. Native acceptance NOT RUN.

Stage 13 adds `ai/waypoints.json`, an exact saved inspection copy of the inline planning document. It is not auto-activated; keep the two in sync when changing native setup.

## Living World receipt integration (stage 5a)
The existing native waypoint command owner records each verified newly queued movement request into both the actor's episodic memory and affect using a paired, revision-fenced transaction. Topic 1 means an accepted route request; the joy impulse represents anticipation, not successful arrival. The existing planner, movement owner and route milestone state remain unchanged. The native runtime inspector exposes exact historical IDs and current derived affect. The existing GameCore fixture checks receipt counts and replay; build and tests pending. Motivation, group planning and authored LOD activation are not yet enabled in this demo.

## Collective Living World route (stage 5c)
The example rules now opt into `livingWorld` with a separate placed authoritative observer, canonical world LOD config and shared advisory caps. Three same-seat planner actors obtain one persistent group plan assigning distinct authored route lanes (demo preferences reverse lane order). Individual caution/ambition and memories select next-milestone versus expedition goals through the existing planner; HTN/BT still follow their authored reactive graphs. The first collective milestone is a physical arrival barrier before any member may issue its second movement. The learned actor remains independently controlled by its pinned model. Actual canonical GameCore order authorization rechecks assignment; physical arrival, not a queued order, advances RouteProgress. On loss or expiry of the group plan new grouped orders fail closed; this small example does not implement regrouping. Remove `livingWorld` and set legacy caps/tick budget to restore the previous route mode. Native build, visual capture and verification pending.

## Authoring Living World profiles (stage 5d)
AI Graph assets support optional `livingProfiles` (up to 256 unique positive numeric IDs), each with six ordered traits, emotional recovery rate, memory capacity and confidence decay. In Studio AI Graph, edit profiles and apply them to the draft; the native graph validator canonicalizes the document and existing guarded Save uses Asset History. MCP uses existing ai_graph_catalog, ai_graph_validate, ai_graph_get and ai_graph_set, with project lifetime and expected original on writes. The native waypoint module explicitly binds each actor's profile ID from its embedded planning config and initializes ECS components at setup. The external AI asset is a reusable authoring document; it does not automatically replace embedded rules. Copy the validated planning config to the project rules using its existing rules owner to activate changes, then restart. Runtime Inspector displays detached live memory, personality, affect, current group plan, planner goal, decision LOD and reserved credits; no live profile mutation or new live MCP inspector is introduced. Built Studio/MCP verification pending.

## Online learning (Learning 2.0 stage 1)
Opt in by setting nativeModules[0].config.onlineLearning=true, planning.sharedBudget.learned=512 and planning.tickCredits=5760 for the existing five-participant collective lab (1152 credits per visit). With the previous standalone configuration, use a matching total budget; do not lower any other required cap. Only the pinned-model actor attaches an AiOnlineLearningComponent. Accepted movement receipt opens exactly one trial; a later authoritative idle/position observation rewards actual arrival (+1000) or an unsuccessful terminated route (-500). Unobserved timeout is cleared without fabricated reward. The existing route owner, learned action mask and command admission remain authoritative. Frozen model weights do not change. This two-milestone scene is only an integration example, not a long-horizon learning benchmark or convergence claim. Opt-in remains off in shipped rules until acceptance. No build or test run.

## Living World Integration — stage 6a
The shipped rules now explicitly enable `onlineLearning` and `decisionAnalysis`. Five full shared visits reserve 8960 credits/tick (including the existing Group/Motivation caps; Learned 512, Prediction 128, Counterfactual 512). The external `ai/waypoints.json` inspection asset matches embedded planning settings. At the existing before-planning barrier, RouteAnalysis computes an authorized pre-action success/failure forecast for the canonical next route action, with an explicit illustrative prior (four successes, one failure) and adjustment from completed same-action reflection history. The accepted GameCore receipt captures this forecast, and only the later physical idle/position observation records actual utility (+1000/-500, expressed ×1000 in reflection). The existing learned actor also records verified outcome rewards, with a mask restricted to the currently legal route action. Final arrival can trigger a last reflection summary even after learned movement is complete. Select an actor in the existing Studio Runtime Inspector and expand Prediction, Counterfactual and Online learning; proposal status and historical outcomes are intentionally distinct. This finite route has only one legal next action, so no fictitious alternative strategy is supplied. No learning convergence, dynamic settlement, or alternative-route benchmark claimed. To restore the previous collective configuration remove both flags, set Learned=32, remove Prediction/Counterfactual caps, set tickCredits=3360; for original non-collective mode also remove livingWorld and Motivation/Group caps, set tickCredits=160. Build instructions above remain applicable. Source only; build, visual capture and acceptance deferred.
