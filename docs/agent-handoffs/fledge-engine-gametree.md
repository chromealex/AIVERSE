# fledge-engine — stage 44: the search for a move is a package

Owner: engine. Branch `claude/project-thread-85kgdi`, target `6.0.0`. After docs/agent-handoffs/fledge-engine-graphs.md.

- Deleted `bots/TurnSearch.h` with `NEMI::lib_turn_search` and its part of `library_policy_mechanics`: only that test called it,
  and Fledge has it as package `gametree`. There is no C++ in its place: a game in C++ that included the header has to
  move its rules to Fledge.
- The skill `nemi-turn-search` stays and tells how to use the package.
- `tools/skills/policy_packages.py` writes old paths over newer entries of the catalog. It was only corrected here, not run.

Results (Linux container): the steps of the skill were done in a new project, both searches find the right move. CTest
`library_policy_mechanics` and `genre_registry` pass, catalogs and the audit of the skills are without errors.

Next: `zstd`. `BehaviorPlanning.h` and `BehaviorHtn.h` move together with the rest of the behavior code, as the package `planning`
does not record the trace that its editor shows.
