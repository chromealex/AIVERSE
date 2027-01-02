# Standalone headless for copies of scripted projects
Apps, claude/project-thread-85kgdi.

Implementation aa7e77fc35. Script.cpp scriptFiles selects the ordered, deduplicated simulation entries separately from views. Compare each map and its composed rules against the built-in headless_rules.fdg registrations. Match imported Lua bytes too. Ignore declared view-only scripts under scripts/view. Reject extra Lua sources, new simulation entries and native factories. Recheck at build time to catch edits even with unchanged timestamps. No changes to protected builds or explicit overrides.

Copied boss_arena, extraction, perk_arena and scripted out of the installed templates. fledge_headless_catalog_auto.py passed both modes, stale helper, changed view, unlisted map, changed script list and C++ factory cases. fledge_headless_auto_lab.py passed including copied projects. fledge_headless_data.py passed separately after correcting a redundant command-line argument.

Release ARM64 tools/fledge/headless_speed.py vs pre-switch 257968fad3, seed 1 and one worker. Exact logs and final checksums matched across 14 cases. Median loop ms native to Fledge, deterministic then float, eight runs at up to 60 seconds:
- boss_arena 18 to 16.5 and 16 to 15. Float p95 rose 18 to 19 us, also in 24 runs. Mean step decreased 11.68 to 10.67 us on repeat.
- extraction 9 to 6 and 8 to 6. Crossfire 10 to 6 both modes (16 and 24 runs).
- perk_arena 18 to 17 and 19 to 18.
- scripted 99 to 83 and 100 to 87.
- At 400 ticks in six runs lua_lab 67.5 to 30.5 and 66.5 to 30. Bench 330 to 83.5 and 325 to 84.5.

31.3% switched, 58.0% written. This changes selection only. Measurements used existing Release runners for the same projects. Next investigate float boss_arena tail time and extend verified registration coverage. Unsupported Lua still needs the compatibility runner.
