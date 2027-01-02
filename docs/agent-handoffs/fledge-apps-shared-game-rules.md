# Offline game rules on shared maps

Plan ec6b430cb7, implementation 3f69f49818, differential playtest c18524b13b. Base e58985065b on 6.0.0.

A grid match with actor content still uses the game host for offline play and replay. Before this change the mixed host accepted Bench in either document and standalone refused both as actor rules. The game path now validates the same sources before and after embedding views, including restart and playtest. AUTO follows the same scope. Pure arenas, voxel games and network roles do not inherit this exception.

## Checks

- Eight Fledge module tests passed (headless_actor, headless_project, headless_rules, headless_playtest, headless_playtest_admission, headless_playtest_finish, battle_project, actor_server). Rechecked headless_actor with embedded view and voxel cases. AUTO lab passed.
- Release standalone rebuilt. Run tests/tools/fledge_headless_actors.py with mixed and standalone binaries and --game-direct. At 100 ticks both agreed on 4e3e8f2a56891b15 (rules) and 626e78bbeb951237 (map). Identical checkpoint logs, saves and AI files. Both replay directions and both resumed runs passed. Each of three restores checked 40 ticks from tick 40.
- At 60 ticks the reports, replay contents excluding build ID and replay output matched. PNG byte comparison failed. The mixed host encodes RGBA, standalone encodes opaque RGB. The regression test compares dimensions and every decoded RGBA byte including alpha for both registrations. Incident and final pictures matched at 384 × 288.
- Seven alternating pairs after warmup, seed 7, workers 0. Median simulation time for direct rules was 270/271 ms mixed versus 10/10 ms standalone. The mixed host includes bridge costs. For the pre-port comparison use 257968fad3 against standalone with identical bench_documents("game") and archived bench/scripts/bench.lua as scripts/bench.lua when registered. At 100 ticks the plain, rules and map cases took 16/17/17 ms versus 10/10/10 ms. Wall medians were 33.3/34.6/35.2 ms versus 20.0/20.5/20.9 ms. Checksums and logs agreed in all three pairs of hosts. These are local results for this fixture.
- Shared actor cross-load, timeline and direct rules passed. All 108 standalone headless checksum lines matched the native reference. Progress remains 31.4% switched and 59.8% written.

Next check the remaining native-only project adapters before removing the fallback. No client, protected project or network transition is claimed here.
