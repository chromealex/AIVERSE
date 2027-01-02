# Nemi on Fledge — pause at stage 147

**Resumed on 2027-01-02 and done:** see the [results of stage 147](fledge-apps-interpreter-sources-results.md). What follows is the plan as it was written. Target `6.0.0` in chromealex/AIVERSE. The release already contains the earlier port branch. Start from the latest release tip.

The last landed engine tree is `971fa45028` (stage 146, implementation `5aac206c5d`). Stage 147 has only the plan `8d9b5b3bff` and this handoff. The working tree was clean after the agents stopped. No stage 147 implementation, benchmark or runtime test has run.

`python3 tools/fledge/progress.py` on the release measured **31.4% switched, 59.8% written**. The baseline is 981,936 lines, with 673,732 remaining and 279,358 ready for callers. These are engine-wide figures.

## What works today

- [Scripted](fledge-apps-scripted-notices.md) and [Perk Arena](fledge-apps-perk-view.md) complete the four stock template conversions. Run `python3 -m tools.fledge.migrate_rules SOURCE NEW_DIRECTORY`. The converted copies retain Fledge views. Installed originals are untouched. Wizard JSON uses [its own exporter](fledge-apps-wizard-json.md).
- [Stage 146](fledge-apps-interpreter-rules.md) rejects Lua project sources on interpreter headless, including old projects on load and replay. Keep the originals and recordings together. The interpreter supports editable Fledge ticks and the [C/C++ extension interface](fledge-apps-compiled-extension.md).
- Deterministic macOS arm64 Release passed 32 opening hashes, all three restore paths on 30 templates, 11 targeted CTests and six module suites. C Pulse took 10.71 ms before and 10.67 ms after over 55 paired runs of 2,400 ticks. The generic binary went from 68,111,984 to 66,276,656 bytes. These are stage 146 results.
- Release linking discarded the legacy parser symbols. The compiler still emitted their static definitions in `program.c`. Builds without the interpreter and the mixed C++ fallback still support Lua. [VehicleRace](fledge-apps-actor-host.md) stays on the previous native route pending a faster full race. The full engine and client still need work.

## First work after resumption

Read the [main handoff](fledge-port-for-codex-2026-12-29.md) and [switch map](fledge-switch-map.md). Follow AGENTS.md. Verify the compiler against `engine/fledge/generated/VERSION` (currently `7e23e18aa9`), then run `fledge fetch --locked` in `engine/fledge`. Use the designated build volume. Preserve the previous Release runner, interpreter library and generated C for comparison.

1. **Fledge author.** Isolate legacy helpers in `game/headless_rules.fdg` and `game/twin_hook.fdg` under `engine/fledge`. Check the external reads of `bindings[id].active` in `game/native.fdg` and `b.cache` in `tests/fledge/modules/twin_identity_test.fdg` before changing the binding layout. Preserve live Fledge programs, diagnostics and the native extension ABI.
2. **Independent reviewer.** Use the actual interpreter staging path in `tests/tools/fledge_parity_isolation.py`, `fledge_project_interpreter.py` and `fledge_interpreted_commands.py`. Check that the staged tree excludes `game/lua_tokens.fdg`, `project_hooks.fdg`, `headless_twins.fdg`, `twin_tick.fdg` and `wizard_data.fdg`. Prove the original checkout remains intact and that normal staging still works.
3. **Integration and performance.** In `tools/fledge/build_battle.py`, inspect `stage_sources` and the interpreter flag. It currently symlinks the game directory where supported. Never rewrite a staged file through that symlink. Fledge resolves imports before eliminating feature branches. Check imports in headless_cli, headless_rules, twin_hook, wizard_binding and battle_project. Verify the generated C as well as linked symbols for both generic and C-provider builds. Recheck C++ bindings, Pulse parity, live replacement, saves, replay and paired Release timings.

Run `python3 tools/fledge/module_tests.py`, including twin_identity, headless_rules, wizard_binding, battle_project, headless_project, project_hooks and headless_actor. Repeat the stage 146 catalog and interpreter checks with the previous runner as control. Keep the no-slowdown gate and record failures. Add a separate results handoff, check the feature manifest and privacy, then integrate via `GENERATED=1 tools/fledge/land.sh 6.0.0` and verify the remote SHA and progress. Continue with the remaining non-interpreter and native paths. The final target is a Lua-free engine with Fledge interpretation and C/C++ extensions.
