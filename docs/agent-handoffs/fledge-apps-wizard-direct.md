# Direct Wizard generation for standalone headless

Plans 49eb93d750 and 732f5afb98, generated editor 118d1f958e,
implementation 55d4409f5e for 6.0.0.

Run python3 -m tools.fledge.wizard_generate PROJECT NEW_FOLDER --spec ANSWERS.json
with FLEDGE set to the pinned compiler. Fetch the locked dependencies of
apps/editor/fledge and engine/fledge first. Start with a plain game and
at least one map. Leave upgrades or a dedicated tutorial enabled for a
simulation binding. The destination must be new and outside the template.
The Python host checks the source inventory, paths and unique JSON keys
before running the interpreter on a private copy. It verifies the resulting
catalog before publishing. The internal wizard_standalone.fdg entry expects
these checks. No art import, platform launch or agent invocation is needed.

The editor's Wizard modules generate the rules and lesson with wizardData,
the steps and upgrades as JSON and the existing Fledge views. The unchanged
client format is still available through the editor. Script.cpp refuses
wizardData before reading any scripts in a host without these registrations.
Keep wizard_export for existing stock Lua projects.

## Checks and fixes

- Both Fledge entry checks passed with the existing sound precision warning.
  Regenerated editor C passed syntax checking. Native nemi_fledge_wizard_tests
  and nemi_script_data_test passed. Existing fledge_wizard_json.py export
  checks passed. The direct generator created ten maps with default answers.
- Six modules including their dependencies passed 409/409 in each of fixed
  and float, JIT and interpreted. The new case covers 10 percent health.
- At first the bot spent the starting gold on workers. The fixture now
  prices a worker above the starting budget. Comparing the saves then
  revealed a one-step multiplier difference. Script.cpp fxNew divides
  two Real values, truncating to 72089 fixed steps for 110/100. The previous
  ratio helper produced 72090. The bonus handler now uses division.
- tests/tools/fledge_wizard_direct.py RUNNER --compare NATIVE compared
  deterministic Release arm64 with the original 257968fad3 C++/Lua host.
  Both maps matched sampled checksums and save bytes at tick 20, restored
  three ways, loaded and replayed. Seed 7 ended at 6831befefdd569fd and
  b2c44e9e32e5d091 after 60 ticks. After 4800 ticks the checksums were
  f4663b199432cfbd and 20dcfeada99665bf. Eleven alternating paired elapsed
  medians in ms were 30.97 to 13.78 on base and 34.96 to 14.33 on tutorial.
  This measures the runner, excluding project generation.
- Structural feature check passed. Progress remains 31.4% switched and
  59.9% written. This stage removes no legacy client implementation.

Next connect the client match host to the shared Fledge registrations
before switching the editor default and retiring its Lua kit. Custom
scripts and native project factories still need independent parity checks.
