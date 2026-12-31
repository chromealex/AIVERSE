# Original document identity for rule reads

Base deaf61e3df. Registration 709e1e94ef. Implementation a02bb4bcef.
Shared progress 31.4% switched, 59.3% written.

## Scope

Compared Json.cpp and Json.h, engine/fledge/RulesDoc.h and the recursive
observation in engine/data/fledge/RuleRows.cpp. game_access.fdg writes
JsonRows directly from game_data.Node, including explicit list, object,
member and text rows. The reverse operation is the existing game_data.tree.
Only observed sources retain an index of original objects. The rules_doc
callback feeds game_document.AccessLog with separate key, iteration and
typed default events, keeping duplicate reads and failed reads. Manually
created wrappers and synthetic rows have no original object. An inner
reader can disable logging without changing the enclosing reader. A full
RuleRows walk is explicit and composition stays silent.

game/project_modules calls game/resource_goal.setup for Income and the
four ResourceGoal projects. This setup uses the same book with logging
disabled. setup_logged lets tools observe actual ordered validation.
The former conversion to JSON text and back is gone from this path.

## Verification

- Linked tests/fledge/compare/old_sums/json_access.cpp with the original
  Json.cpp, Fixed.cpp and existing Fledge archive. Fixed and float
  produced the same 16 row records, seven key events, one traversal and
  five defaults including the failing conversion. The instrumented Income
  reads follow examples/native/income/Income.cpp in order.
- In both modes the pinned interpreter passed 33/33 importing
  json_access_test and game_document_test, including rules_game.load_rules.
  resource_goal_test passed all four cases per mode using the Income,
  ResourceGoal samples and native configuration rejects filters.
- fledge check passed for engine/fledge/game/resource_goal.fdg and the
  editor, nemibuild and programs package roots using nemi_editor_fdg,
  nemi_build_fdg and nemi_tools_fdg respectively. Editor and programs
  reported existing f32 precision warnings. Only the engine imports the
  new module. No package links, regeneration or full build were needed.

## Boundary

Keep Json.cpp and Json.h outside Ready. Explicit readers cover the
standalone rule book path. The native tools in apps/editor/core/CheckOps.cpp
and SchemaOps.cpp still install an implicit thread-local listener across
a mixed loader. Further work must preserve that scope for direct tree
queries and pass observations into the existing heard_keys lint, schema
and prune consumers. The tests do not establish parity for oversized
documents, NaN payloads or locale-dependent conversions.
