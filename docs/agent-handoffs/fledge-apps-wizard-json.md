# Wizard data for standalone matches

Plans b0426c7cd7 and 28280da6aa, implementation 305e48be25 for 6.0.0.

Run python3 -m tools.fledge.wizard_export PROJECT NEW_DIRECTORY from the
repository with FLEDGE set to the pinned compiler. Keep the output outside
the original project. engine/fledge/tools/wizard_export.fdg reads only
the two stock handlers through wizard_binding and converts their restricted
tables to JSON. This also handles the two comment lines emitted by the
tutorial generator. The export validates its result with the AUTO catalog
before publishing the copy. Original files and existing replays stay with
the old project. Template-specific scripts are outside this conversion.

wizardData in rules and maps names scripts/wizard/meta_config.json and
scripts/wizard/tutorial_steps.json. Ordinary simulation scripts go first,
then the bonus and tutorial in that order. The shared battle_project and
headless_rules paths validate the list and embed the data for fresh state.
Require-like text in a step never names an additional file. The catalog
and rebuild guard cover exact data bytes and individual map assignments.

## Checks

- Compiler checks passed for the exporter, catalog, headless CLI, battle
  CLI and actor server. Six module files plus dependencies passed 408/408
  in each fixed and float JIT and interpreted run.
- tests/tools/fledge_wizard_auto.py passed both modes, source and order
  guards, missing, malformed, mixed, duplicate and linked input cases.
  The universal catalog fixture and structural feature check passed.
- tests/tools/fledge_wizard_binding.py passed the installed LF and CRLF
  kit test. With the original 257968fad3 C++/Lua executable and rebuilt
  deterministic Release standalone, the original-format checks matched
  logs, save and AI bytes, replay and load in both directions.
- tests/tools/fledge_wizard_json.py exported a two-map project with hints
  and the Fledge view, and a bonus-only project. Rejected modified active
  and unused handlers. No Lua files remained in these copies. Matched
  sampled checksums, verified restore, replay and resume per format.
  Seed 7 ended at 89dd69f1622dbc8d and 9473e78176372aa2 after 60 ticks.
  At 4800 ticks the bonus and tutorial checksums were 3a13a0e5a08e2123
  and eb21ef7e1f42b738. Eleven alternating paired elapsed medians in ms
  were 32.28 to 13.76 and 38.50 to 16.73 respectively.

The legacy desktop client does not register wizardData. Use the export
only with standalone Fledge. No full client, network session or device
test here. The editor still produces the old files. Next make Wizard
emit this data directly for Fledge and switch the client before retiring
the legacy kit. Progress 31.4% switched, 59.9% written.
