---
name: aiverse-behavior
description: Use AIVERSE C++ behavior capabilities for fsm transitions and utility selection, including native modules of external game projects.
---

# AIVERSE behavior

Resolve paths relative to the engine root. Read `libraries/catalog.json`,
`docs/libraries.md` and `docs/native-modules.md` before integration.

## Select and integrate

- Layer: **simulation**. Current coverage: FSM transitions, utility selection, bounded GOAP and HTN policies, reactive behavior trees.
- Read `libraries/include/aiverselib/Behavior.h` as the current API authority. No Lua implementation is required.
- Save current NativeState explicitly. Definitions are immutable. Utility ties choose smaller ID. GOAP/HTN searches and BT evaluation are side-effect-free; the ECS command owner revalidates and commits proposed actions.
- Call `aiverse_native_module(...)` in the external game native/CMakeLists.txt, then `target_link_libraries(aiverse_native_<id> PRIVATE AIVERSE::libraries)`. Include `<aiverselib/Behavior.h>`. The engine defines the target before loading game modules; do not add a second libraries subdirectory.
- Use `examples/native/libraries` as a compiling project-local example.
- Pin with `python3 tools/libraries/catalog.py pin behavior --project /absolute/game` for C++ foundation entries; verify with the same command using `verify` before upgrading.
- Do not copy algorithms into the game. Extend the common library if a reusable operation is missing.

## Contracts

IDs and indices are zero-based unless documented otherwise; task worker IDs are positive.
Keep definitions immutable. Store persistent gameplay values in NativeState values/arrays,
reconstruct transient structures locally and write changes back before returning from a tick.
Library containers do not register ECS pools, hash themselves or serialize automatically.
Never retain references across rollback. Validate commands before calling helpers.
No floating-point scores or platform RNG in simulation. Supply sim.rng() through an explicit adapter
with the documented integer range. Resolve ties deterministically; sort entity inputs by index.
Presentation.h is presentation only and must not drive simulation outcomes.

## Verify

Run `python3 tools/libraries/catalog.py check`, `python3 tests/libraries/run.py` and
`python3 tests/libraries/native_consumer.py` after integration changes.
For simulation integration run full engine tests and headless restore/template checks from AGENTS.md.
Coverage is deliberately bounded by the catalog. Pure policy checks do not certify native ECS, Studio, MCP, full behavior graph authoring or the entire universal AI block.

Build selection: `AIVERSE::lib_behavior`; native OBJECT modules call
`aiverse_native_use_libraries(target behavior)`. Only this header library and its
declared dependencies are selected. See `skills/catalog.json` for dependency and responsibility routing.

## AI planning API (0.3.0, integration in progress)

- `<aiverselib/BehaviorPlanning.h>`: `planActions` accepts a 64-bit Boolean fact snapshot, goal conditions, positive integer action costs, stable IDs and state/work bounds. It returns a minimum-cost plan only on Found; invalid definitions, exhausted bounds and unreachable goals are distinct outcomes. On ties, expansion orders action IDs and frontier (cost, facts). Budget refusal is conservative.
- `evaluateAiTree` accepts a validated rooted tree (sequence, selector, condition, intent), facts and a read-only intent status callback. It proposes at most one running intent per tick; no actions are executed by tree traversal. Max 1024 nodes / depth 64. Reactive, not a memoryful or parallel BT.
- `<aiverselib/BehaviorHtn.h>`: `planHierarchical` decomposes compound tasks into primitive action IDs. Method IDs define preference order, with backtracking when a method cannot satisfy later tasks. Work, depth and pending task limits refuse recursion and runaway plans; first feasible is not a cheapest-plan guarantee.
- `<aiverselib/BehaviorEcs.h>`: optional GOAP adapter; link engine simulation as well as behavior. During setup call `registerAiPlanningComponents` and `addAiPlanningSystem`; register after observation and before validated command dispatch. Input and output have v1 persistent schemas. Bind immutable definitions to the project content identity. The system never commits an action or maintains another facts owner. No per-genre branching.

Focused policy tests: `library_behavior_planning`. Native integration fixture: `ecs_ai_planning_test` (NOT RUN). Manifest: `docs/features/universal-ai.json`. Full AI graph editing, HTN/BT ECS binding, blackboard, global work scheduling and other AI capabilities remain in progress.
