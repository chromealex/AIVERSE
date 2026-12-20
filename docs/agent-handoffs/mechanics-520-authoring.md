# Workshop authoring for eleven mechanics

In progress in `codex/aiv520_authoring_skill` from `origin/5.2.0` at
`3c3272df40`. This stage covers the Studio, MCP and GameCore workflow for
all eleven opt-in map components in the Workshop. Reuse the current owners,
commands and project module. No runtime, graph or build selection changes.

Before the stage, four manifests already documented native skill checks,
four referenced native recipes without acceptance and the three physical
components had no linked recipe. The plan is one discoverable workflow with
English and Russian routing, the existing owner skills and a real disposable
map edit. Check bounds, stale edits, undo/redo, save/reopen, the linked
GameCore consumer and all nineteen commands. Keep graph work separate.

## First recording · 484f079f90379b60981d6ec6b302cc56607d8b2c

The recipe in `skills/workflow/aiverse-project-mechanics/SKILL.md`,
routing, references, all README counts, MCP discovery and editor mutations
passed. The saved Workshop map reached the GameCore consumer.
The [first recording](../evidence/mechanics-520-authoring.json)
and [log](../evidence/mechanics-520-authoring.log.txt) ended with exit 134.
The shared action executable had changed after the preliminary pass and
required a graph absent from this branch. This run does not grant acceptance.

For a matching run, compile `tests/libraries/mechanics520_actions_tests.cpp`
and `examples/native/mechanics520/native/Workshop.cpp` from this checkout
in the dedicated external directory. Reuse only compatible read-only
GameCore archives and registration objects. The isolated action test then
passed. Next repeat the recorded checks with this executable. Mac quick
and live Studio were not run.
