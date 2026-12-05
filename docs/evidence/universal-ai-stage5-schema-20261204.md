# Universal AI stage 5 — authoring schema evidence

Date: 2026-12-04. Isolated Linux Python validation with jsonschema Draft202012Validator. The script, schema and examples were reconstructed/copied into an isolated repository-relative layout; all seven exact Git blob hashes match the branch:

| Source | Git blob SHA |
|---|---|
| docs/schemas/ai-authoring.schema.json | e85e78406e3376517bb55f1d0316c3f2e744ae75 |
| examples/libraries/behavior/planning.json | 5c71271ee3f28ed548f2251cb37291240a67a74b |
| examples/libraries/behavior/model.json | 697586b3624edc5024485df9533118f226506443 |
| examples/libraries/behavior/dataset.json | bc8f4f581ee3e002d1260da6c1298a75e1a1906f |
| examples/libraries/behavior/director.json | 40cba3bcd0e2179b02562aa22f2a6ea2df699956 |
| examples/libraries/behavior/environment.json | f643b0187c941fa8d01718308cbe416bc5c2b1da |
| tests/tools/behavior_schema_test.py | 9f8f89062b95e639079318eec26ed4a4f2715ab8 |

Executed: `python tests/tools/behavior_schema_test.py`.

Result: exit 0; `PASS: 5 valid samples; 16 malformed schema cases rejected`. Schema itself passes Draft 2020-12 validation. Cases reject unknown fields, wrong versions, empty BT child list, HTN-only field in GOAP, wrong model weight length, numeric rather than string dataset ID, zero director slew and noncanonical tag mask.

This proves only structural JSON-schema preflight. Cross-reference, exact integer and semantic graph validation, CLI training/export and ECS integration are not proven by this run. Local full checkout failed DNS; raw source download also unavailable. C++ builds, `library_behavior_data`, `library_behavior_cli`, `ecs_ai_runtime_test`, all native/Studio/MCP and merged-tree Mac acceptance NOT RUN.
