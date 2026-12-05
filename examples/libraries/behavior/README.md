# Universal AI authored planning and offline models (draft)

These are genre-independent, data-only fixtures consumed by the real behavior
loader. They do not constitute a complete playable template.

- `planning.json`: GOAP, HTN and reactive BT over the same action vocabulary.
- `director.json` and `environment.json`: director and EQS tuning.
- `model.json` and `dataset.json`: frozen eight-feature linear policy and
  labelled observations. Sample IDs/masks use decimal strings, including
  values beyond JavaScript's safe integer range.

Build the desktop tool with `cmake --build <build-dir> --target aiverse_ai_tool`.
Validate/canonicalize and train offline:

~~~sh
aiverse_ai_tool planning examples/libraries/behavior/planning.json
aiverse_ai_tool director examples/libraries/behavior/director.json
aiverse_ai_tool environment examples/libraries/behavior/environment.json
aiverse_ai_tool dataset examples/libraries/behavior/model.json examples/libraries/behavior/dataset.json
aiverse_ai_tool train examples/libraries/behavior/model.json examples/libraries/behavior/dataset.json 4 1
~~~

The tool writes canonical JSON to stdout for planning, model, dataset and
train. Redirect to a **new** file if desired. It does not update the source
model, game or network. A project defines the eight feature meanings and
provides authorized, labelled demonstrations; training accuracy is not
guaranteed. Never train a live simulation model.

Native setup (link `AIVERSE::lib_behavior` and the existing engine Json/simulation
target; no genre module required):

~~~cpp
#include <aiverselib/BehaviorData.h>
#include <aiverselib/BehaviorEcs.h>

// During GameModule::setup, after installing the observation owner:
auto authored = aiverse::lib::readAiPlanning(aiJson);
aiverse::lib::registerAiPlanningComponents(sim);
aiverse::lib::addAiPlanningSystem(sim, "ai.plan",
    std::move(authored.definitions), authored.tickCredits, authored.desiredPeriod);
~~~

Attach planning input, intent and dispatch components to participating entities.
The existing observation stage refreshes sampleTick and semantic revision; the
existing command owner revalidates and commits proposed actions. Do not copy
authoritative gameplay state into AI. For a director, initialize its difficulty
inside the configured minimum/maximum. For learned inference, install the
validated frozen model on an ECS entity and bind input references to that entity.

See `docs/schemas/ai-authoring.schema.json#/$defs/planning` (or model, dataset,
director, environment). The C++ loader additionally validates integer spelling,
exact uint64 ranges, cross-references, conflicts, graph topology and budgets;
JSON Schema is only a structural preflight. BT root is node index zero and child
order is significant. HTN recursion is allowed by the policy but bounded at
runtime. This stage does not install a Studio graph editor or MCP endpoint.

Acceptance targets: `library_behavior_data`, `library_behavior_cli`,
`ecs_ai_runtime_test`. See the stage 5 handoff for actual verification.

## Authored shared runtime example (stage 7b)

`shared-planning.json` adds optional `sharedBudget` caps for seven decision channels and a `capture` label vocabulary to the same planning document. The sum reserves 9121 declared credits per actor; this is not CPU time. Legacy planning files omit both fields and keep standalone planning/no recording.

Native setup after the observation and SOCIETY stages:

~~~cpp
#include <aiverselib/BehaviorAuthoredEcs.h>
auto authored = aiverse::lib::readAiPlanning(aiJson);
// Only an explicitly authorized project command owner may pass true:
aiverse::lib::installAiAuthoredRuntime(sim, std::move(authored), true);
~~~

Register remaining decision channels afterward; attach participating entities and refresh observation revisions before the shared budget stage. Capture configuration is not a recording hook; only authorized accepted commands with verified receipts may record samples. No training of live models.

The `ecs_ai_shared_channels_test` now reads this authored asset and exercises the explicit authorization gate, all seven channels and capture replay. The C++ test is registered but NOT RUN. Studio/MCP saves do not automatically install definitions.
