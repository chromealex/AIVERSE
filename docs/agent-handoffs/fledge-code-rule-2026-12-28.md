# Rule: new code is Fledge, not C++ or Lua

Owner's words, 2026-12-28: write down for the agents that Fledge is now written instead of C++ and Lua. Base: `main` at 8c322a18.

- The rule: `docs/agents/contracts/architecture-common.md`, a baseline section in `contracts/index.json`, and one line in `AGENTS.md`.
- It replaces the rule of 2026-12-05 (gameplay in C++, UI logic in Lua). Pointers in the skills new-feature, new-mechanic,
  skill-authoring and lua-gameplay, in `native-modules.md`, `scripting.md`, `lua-coverage.md`, `using-aiverse.md` and the project template.
- Not words of the owner, but how the rule is made to work today: fixes may stay in the language of their file, and bridges in
  the old language are allowed where the engine cannot call Fledge yet.
- `lua_policy.py` and the text of the agent bridge still name the native C++ module as the place for gameplay: the engine has no
  other one yet.

Checks: contract routing 0 errors, skill and library catalogs valid, skill references 0 errors, `tests/feature_gate_test.py` 27 of 27.
`audit_compliance.py --base origin/main` FAILS with 7 paths that no manifest covers: a change of the rules alone has no manifest,
and those that list these files need new test reports first.

Mac quick NOT RUN: no Mac here, to be done after the merge. No code changed, so no engine build.

Next: when 6.0.0 has the Fledge build, name it in the rule in place of the branch of the port.
