# Fledge, apps: stage 80, what the loader of a game asks for

- `apps/editor/fledge/heard_keys.fdg`: keys of rules and maps that nobody reads with the name that was meant (`rules_lint`), the keys of the format
  (`rules_schema`), and values that say what a missing key means anyway (`rules_prune`).
- `apps/editor/fledge/HeardKeys.h` turns the questions of the loader (`JsonAccessLog`) into numbers and takes the values out of the document.
- `apps/editor/core/SchemaOps.cpp` (302 lines, now 208) and `PruneOps.cpp` (243, now 112) load the game and listen.

Compared outside of the tree with the C++ from before: ten projects of `demos/` and `examples/`, 300 forms of each with keys that are
misspelled, renamed or doubled: the 6000 answers of the check and of `rules_prune` and both lists of `rules_schema` are the same.
Times: the check of a project 1.3 to 2.0 ms instead of 1.5 to 3.1, `rules_prune` 0.9 to 2.8 instead of 0.95 to 3.6, `rules_schema` 410 to 530
instead of 620.
