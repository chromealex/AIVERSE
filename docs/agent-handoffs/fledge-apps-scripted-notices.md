# Scripted project notifications in Fledge

Base ecb2559c98. Plans f6a8ab8e08, 4d4666d8b2, 2ec8e69328. Implementation fe06e8fff0. The engine measurement remains 31.4% switched and 59.8% written.

Run python3 -m tools.fledge.migrate_rules SOURCE NEW_DIRECTORY for the stock Scripted project. The tool verifies the Lua source hash before substituting scripts/view/notices.fdg, preserves the original and refuses a conflicting target. Explicit --omit-stock-views is still available for a simulation-only copy. Perk Arena still requires that option. No installed template was modified.

The view reads trained counts from both sparse and dense ScriptStore tables. GameViewScriptFledge.inl exposes the simulation tick rate during a frame and distinguishes absent message text from a present empty string. tools/fledge/scripts.py registers the migrated script for default client builds. The separate view library was still at daf7494932. Regenerated at engine pin 7e23e18aa9, normalized loop whitespace in the generator and reran scripts.py --check (11 scripts).

## Mac arm64 deterministic Release checks

- tests/tools/fledge_direct_rules.py STANDALONE --compare ORIGINAL --templates TEMPLATES passed against 257968fad3 including Lab, 21 bench maps and four installed templates. Scripted without any Lua matched all checkpoints through tick 700, 381883c776315e71, including three restore methods across the chest, load and replay. The new guards rejected edited and conflicting views. Eleven paired runs took median 13.036 ms in steps versus original 38.306 ms and wall 28.161 vs 69.302 ms. Headless never executes the view.
- CTest fledge_view_scripts passed. From the repository run nemi_fledge_view_scripts_tests --notices with the installed Scripted notices.lua. Compared two players and spectator, empty and missing messages, lost thresholds, trained counts, timer rollover and hide. Frame cost on a stationary simulation was 263 ns Fledge vs 652 ns Lua (median of 11 runs, each best of five batches of 20000 updates). An initial helper omitted the CLI flag and was excluded. Linker warned about common data alignment. No rendered frame or full client build here.
- Additional scripted comparison through OFF matched 700 ticks but took 651.073 ms in steps vs original 38.657 ms. On the same OFF executable comparing migrated and original inputs yielded 635.955 vs 633.929 ms. Keep OFF out of the default migration route. This stage only changes what the opt-in copy tool delivers and the view host. It does not fix mixed simulation speed.

Next port Perk Arena offers, choice commands, XP display and ground overlays before removing the last omit requirement. The legacy project parser and the mixed host still need separate work.
