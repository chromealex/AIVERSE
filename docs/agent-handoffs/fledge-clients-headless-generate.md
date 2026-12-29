# Headless map generation · 2026-12-29

Implementation `ec2dd12e58`.

Reference `apps/headless/main.cpp` play and `engine/game/gen/MapGen.cpp`
mapHash at `6055569d9f`. `game/headless_generate.stage` writes the request
with the selected template, preset, match seed marker, player count,
symmetry and optional params to `<record>.map.json` or to a unique scratch
directory. `headless_options.Args.generated_path` holds the request path
without changing the original map option. The replay uses the request
and reads the template relative to the project. As in the original host,
the request must remain available for future replay.

`game/headless_project.open` returns the game generator's actual map from
the prepared match book. `headless_generate.report` writes the map with
two-space indentation even in quiet mode when requested and formats
the compact map hash, object count, size or planet layout, path lengths
and warnings. An output write failure is reported explicitly.

Direct filtered runs of `tests/fledge/modules/headless_generate_test.fdg`
passed 3/3 fixed and 3/3 float. They checked the seeded request, replay
setup checksum, generated map export, quiet output, scratch path, invalid
JSON, planet report and failed write. A separate C++ probe linked with
the existing engine parsed the exported 36x24 field map (seed 7) with
Json::parseFile, used dump(-1) and Hasher::bytes as in mapHash, and gave
`5c60962bee7424b2` for both exports. This verifies the reported hash of
the generated files. No separate native terrain build was run.

The CLI owner must call stage before preparing the project and prepend
the nonempty report to console output, including setup-only mode. Check
the standalone CLI after integration. No all-module run at this stage.
