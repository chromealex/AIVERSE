# Project AI selection at match setup

Implementation 017490c2d7.

Branch `codex/nemi-dec29-port`, starting revision `8c0fb8252f`.
Last tracker 31.3% switched and 56.0% written.

Compared the replacement registration in `engine/game/AIControllers.cpp`
and the order of `GameCore.cpp` setup. A compiled project supplies
`project_ai.policies()`. The stock list is empty. The rules loader gets
the policy names together with builtin and scripted, so it checks both
the selected controller and settings belonging to unselected policies.
The same list follows map generation, including the helper match on a
planet. The selected loader receives the ai block and final map before
setupMap. The match retains its controller kind and factory.

`match_setup.begin_with_policies` accepts a caller's set for isolated
matches. The existing begin and begin_with entry points take the project's
policies. No additional snapshot callbacks are registered at setup.
Seat state and its copying are handled by the companion controller work.

The pinned interpreter passed 4/4 in both fixed and float modes in
`tests/fledge/modules/project_ai_test.fdg`. Cases cover replacement,
independent kinds, unknown and mismatched settings, loader failure,
builtin and scripted selection and generated 16 by 16 terrain. No
native executable, cross-host comparison or full suite was run. Next
check a packaged project policy and its seat sidecar across save/load.
