# Standalone battle CLI

2026-12-29. Host `bc5657fcaa` based on `13d9bf18aa` for `game/battle_cli`. Last branch measurement from `python3 tools/fledge/progress.py` was 31.3% moved and 55.4% written. This stage leaves the C++ app and CMake in place.

## Host

`apps/battle/fledge/main.fdg` follows `apps/battle/main.cpp` for the argument split, both output streams and the exit code. The pinned Fledge CLI standard module provides the existing `fdg_cli_eprint` symbol for plain stderr. Check that internal name when updating the compiler. `time.monotonic()` is in nanoseconds and the command interface uses milliseconds. Ping resolves with the default address preference and opens UDP in the resulting family. The transport uses the same three C links as `tests/fledge/system/lines_test.fdg`. The inputs to load stay on the virtual link.

The directory given to `--project` holds `game.json`, as in `UnitBattle.cpp`. The reader checks the resolved path against this directory, including for map and script references. It returns file errors to the command rather than trapping in `read_file`. Projects that require compiled rule scripts need a per-project factory. This generic executable supplies none.

## Verification

- Use the two commands in [apps](../fledge/apps.md#standalone-battle-command). The builder checks `engine/fledge/generated/VERSION` before staging, links engine and transport sources in a temporary directory beside the requested output and runs `fetch --locked` on copies of the manifest and lock. On macOS, Fledge 1.0.0 (`daf7494932`) found all 13 packages locally. A different executable was rejected before output creation.
- The offline test checks the C++ usage line and unknown profile on separate streams, status 2 for a missing key file, status 1 for an escaping map path and the JSON fields from two separate LAN runs. Both normal and `--release` builds passed. HeroDuel (12 virtual seconds) and a temporary script-free project with two drones (40 virtual seconds) finished their single match with consensus, two handshakes and no desyncs. No external network or real keys were used.
- Scanning the first local executables found absolute package-cache names in the compiler's runtime file table. Keep those binaries private. The builder now presents the package cache through a relative `FLEDGE_HOME` during compilation. `fledge check main.fdg` passed with that layout. A repeat build was interrupted while staging links because the build volume slowed down. Once space recovered, the final ordinary build passed both offline matches again. Its 11,976,616-byte executable had zero private path matches. The prior release build predates this path fix and was not redistributed.
- `fledge fmt --check apps/battle/fledge/main.fdg` passed. No Windows, Linux, live control, server ping or full-engine test was run here.

Next, select compiled game rules for projects with scripts and compare live control and ping against a local test server before considering the CMake switch.
