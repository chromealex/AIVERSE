# Headless match load and optional AI state

Implementation b595198e31.

Base `8909504bb1`. Shared progress 31.3% switched and 57.5% written.

## Native comparison

`apps/headless/main.cpp` prints the Loaded line after successful simulation
deserialization and before opening the optional .ai file. Invalid JSON
throws through main to stderr. Bad hex and rejected player archives use
stdout. All three failures exit 2 with no further ticks or recording.
The quiet flag suppresses the Loaded line only. On a planetary map the
earlier Setup line also survives a missing or invalid simulation archive.
`engine/data/Json.cpp` and game_data use the same JSON scanner.

`engine/fledge/game/headless_save.fdg` now returns a structured load report
to `engine/fledge/game/headless_cli.fdg`. The latter preserves earlier output
and routes failures to the native stream. The existing load API and save
format remain unchanged.

## Checks

Before the fix both sidecar cases failed. Fledge lost the loaded time on
invalid hex and reported no stderr on malformed JSON.
`tests/fledge/modules/headless_load_test.fdg` passed 3/3 fixed and 3/3 float
under the pinned interpreter. It checks encoding, rejected state, malformed
JSON, quiet and normal output, primary archive precedence, no replay after
failure and Setup on the real planet-demo map. The existing sidecar tests
passed 2/2 fixed. The existing CLI save, resume, replay and restore test
passed 1/1 fixed.

No compiled binary was run here. Next compare the streams using the same
faulty sidecars in the compiled headless interoperability suite.
