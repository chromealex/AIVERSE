# Game project process skills from game-ai-kit

Source: ZillionWhalesLtd/game-ai-kit at 03eb348 (project template for games built on AIVERSE). The kit's
project-process skills that are game-neutral and run on engine tools were moved into the engine, in English,
with no game names or numbers carried over. Kit skills that belong to a game repository (decision log,
patch-notes hooks, cross-model review, teardowns of other games, pacing against a reference, sprite cutting,
art and sound generation) stay in the kit.

Added:
- `skills/workflow/aiverse-qa-pass` - version QA: notes as test plan, cut, preflight, build, read-only testers
  per instrument, merged evidence report (from running-qa-passes and the game-qa agent).
- `skills/verification/aiverse-feature-critic` - adversarial review of a landed feature (from game-critic).
- `skills/workflow/aiverse-economy-model` + `tools/balance/economy_model.py` (stdlib harness: day plan from
  analytics, run, sweep, target check) + `examples/balance/tier_ladder_model.py` + tests.
- `skills/workflow/aiverse-store-kit` + `tools/store/composite.py` (Pillow, NumPy; already used by other
  tools) + tests.

Extended: `aiverse-unit-balance` (rules for a quotable measurement, owner targets), `aiverse-visual-qa`
(reach like a player, frame strips for time, layer grading, `Looked:` line).

Registered in `tools/skills/catalog.py` WORKFLOWS and aliases; CMake tests `tool_economy_model`,
`tool_store_composite`; README counts 303 -> 307 in all nine languages; roadmap `agents/game-ai-kit-skills`.

Next: MAIN runs the merged-tree Mac quick gate, then marks the roadmap item done on integration.

## Stage 1 evidence

Implementation commit f2bb02b84c494103e0138c12e03d913840a051b3, branch feature/game-ai-kit-skills-20261129,
based on main 60144e734. Report `docs/evidence/game-ai-kit-skills-f2bb02b84.json` (exit 0) ran, in order:
`python3 tools/skills/catalog.py check`, `python3 tests/skills/catalog_test.py`,
`python3 tools/skills/audit.py --strict`, `python3 tools/balance/test_economy_model.py` (11 tests),
`python3 tools/store/test_composite.py` (4 tests), `python3 tools/readme/check.py`,
`python3 tools/site/build.py check`, `python3 tools/agents/check_feature.py docs/features/game-ai-kit-skills.json`.
Linux, Python 3.13, Pillow 12.3. Catalog searches in Russian rank each new skill first. Not run: Mac quick
gate on the merged tree, CMake ctest run of the two new test entries (same scripts, run directly above).
