# Fledge, apps: stage 80, what the loader of a game asks for

- `apps/editor/fledge/heard_keys.fdg`: keys of rules and maps that nobody reads with the name that was meant (`rules_lint`), the keys of the format
  (`rules_schema`), and values that say what a missing key means anyway (`rules_prune`).
- `apps/editor/fledge/HeardKeys.h` turns the questions of the loader (`JsonAccessLog`) into numbers and takes the values out of the document.
- `apps/editor/core/SchemaOps.cpp` (302 lines, now 208) and `PruneOps.cpp` (243, now 112) load the game and listen.

The comparison with the C++ from before and the times are not made yet.
