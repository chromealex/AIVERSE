# Headless map loading for playtest and softlock

Branch `codex/nemi-planet-headless-physics`, base `5d8cc505a4`, implementation
`c49746e94f`. Last shared progress.py reading was 31.3% switched and 58.4% written.

## Scope

In `apps/headless/main.cpp`, play reads the source map with Json::parseFile
before interpreting --gen-params. Its loadMap also uses Json::parseFile before
applyTilesToMap. The standalone runner previously showed raw filesystem errors or
unqualified JSON errors. `game/headless_json.fdg` now owns both byte and text
readers. `game/headless_project.fdg` passes the parsed node directly into
`game/battle_map.fdg`. The string entry point for other callers remains available.
`game/headless_generate.fdg` follows the same ordering for templates.
Tile errors, composed rules and inline parameters retain their own diagnostics.

## Verification on macOS ARM64

Compared the C++ reference from `257968fad3` and a freshly built Fledge CLI
using the RULES and MAP constants in `tests/softlock_mcp.py`, an ordinary game
manifest and the same relative file names. Ran both modes with
`--project p --seed 1 --max-seconds 1` and either `--playtest out` or
`--softlock out`. The matrix covered normal output, --no-frames, missing,
empty and malformed maps, load/record, a zero-second limit, invalid or missing
rules, includes, tiles, heights, unknown goals, bad generation sources and
bad inline JSON. The earlier runner differed on 10/34 invocations. All 34
now match on exit status and both output streams. All ten JSON reports were
byte-identical. All twelve PNGs matched in decoded RGB pixels despite differing
encoding. All five deterministic replay files matched through the numeric mode.
Only the trailing length-prefixed compiler build string differed.

Staged the actor, generation, softlock and playtest files tests together with
locked dependencies. Fledge passed 361 tests in deterministic mode and 4
filtered float tests (`playtest files`). The added CLI tests in
`tests/fledge/modules/headless_playtest_files_test.fdg` also verify that a
failed template read leaves an existing recording sidecar unchanged.

Next run the full integration gate on the merged branch. No C++ source,
build selection or game simulation logic changed.
