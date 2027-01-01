# Headless saves and bot memory

2026-12-29. Port `7f26620451`. Started at `66cf2d528b`, checked at `d26d9a593b` with Fledge `daf7494932`. Before landing, `python3 tools/fledge/progress.py` reports **31.3% moved and 55.4% written**.

`engine/fledge/game/headless_save.fdg` implements the normal match file operations from `apps/headless/main.cpp`. The caller provides a byte writer or reader. The return value is the line to print without its final newline. The host decides whether to suppress the loaded message in quiet mode. The save line uses the full post-save checksum. GPU-TWIN and SIMD exempt for serial archives and file handling.

- `match_run.write/read` own the match bytes. `computer_player_host.save_state/load_state` own the per-seat bytes. All seats participate, even those without previous memory. The extra file appends `.ai` to the save path. It contains two-space-indented JSON keyed by decimal slot with lowercase hexadecimal strings.
- Missing bot files and absent or empty seat strings are accepted. Invalid hex and invalid state have separate errors. As in C++, the main state has already loaded when a sidecar error is reported. A caller must stop on error. The writer explicitly reports failed writes, including the case where the main save succeeded and the sidecar did not. The old CLI ignored stream failures. Registered controller archives are unsupported by the current Fledge bot host. These operations reject them before entering its unimplemented serializer.

## Comparison

A small x86_64 macOS probe used `stateIo` from `engine/game/ComputerPlayerHost.cpp`, the hexadecimal loop from `apps/headless/main.cpp`, and the cached engine JSON objects. Slots 1 and 2, seed 7, default AI settings and no previous memory produced 1,356 JSON bytes with FNV-1a 64 digest `16734967914466531218`. The native match executable was not rebuilt. The native reference covers the sidecar. The match archive was checked through Fledge continuation.

`tests/fledge/modules/headless_save_test.fdg` checks the native fixture, then plays 40 steps and loads a fresh match. The next 20 checksums and the resaved AI state agree. Also checks absent files, malformed JSON, odd and invalid hex, mixed case, wrong slots, damaged archives and host write errors.

Direct `fledge test headless_save_test.fdg` passed **208/208** including imports on arm64 macOS. With `--feature float` the two new cases passed and 206/208 passed overall. Only the known fixed-point assertions in `game/match_setup.fdg` at 361 and 381 failed. The earlier run included three extra network tests before switching to the standard encoding decoder. Removed the temporary test link.

Next, call these operations from the normal loop at load time and the requested save tick. Keep restore verification separate since it also compares snapshots, inputs and script errors.
