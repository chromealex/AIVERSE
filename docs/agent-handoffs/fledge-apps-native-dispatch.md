# Native headless dispatch in Fledge

Base ae3a91a10c on 6.0.0, plan 81e17249d4, implementation e2a8f774ab. The legacy count decreased from 673731 to 673720, leaving 31.4% switched and 59.8% written. The generated library diff includes both numeric variants.

## Change

engine/fledge/nemi_game_fdg.fdg now shares headless_options.mode, headless_json.parse_text_file and twin_parity.plan with the standalone entry. Offline reports run before project selection. Replay without parity reads no manifest. Actor takes precedence over Lua parity only without replay. The native ABI returns two output streams with exit status or eighteen texts with the host action and resolved module, rules and map. The original options ABI remains parse-only. The offline report is now internal. apps/headless/main.cpp retains environment changes for the simulation, native callbacks and exceptions. No new scripting mode was introduced.

## Verification

Built the macOS ARM64 Release deterministic OFF host with the pinned compiler 7e23e18aa9. Compiled main.cpp and the generated game C from ae3a91a10c separately with the same CMake flags and linked the two old objects ahead of the same libraries as the new executable. The first isolated compilation needed the generated directory for the relative gpu.c include. Using -iquote avoided the VERSION file hiding the C++ standard header. The comparison binaries were relinked with matched deployment targets.

```sh
python3 tools/fledge/module_tests.py headless_options twin_parity
python3 -B tests/tools/fledge_headless_dispatch.py --native "$OLD" --fledge "$NEW" --templates "$NEMI_TEMPLATES_DIR"
python3 -B tests/tools/fledge_headless_report_tools.py "$OLD" "$NEW" "$NEMI_TEMPLATES_DIR/skirmish"
```

- Both module tests and tests/fledge/compare/{headless_options,twin_parity}.cpp passed. The new comparison passed command precedence, syntax errors, report files, replay payloads, checkpoints, restore, the empty legacy twin set, FPS actor selection and custom map and rules paths. The report suite also passed desync comparison including damaged and incompatible inputs.
- A directory in place of game.json initially produced a different error. On POSIX opening a directory as an input stream yielded an empty JSON document. The native dispatch now handles that case and the regression test passed. Also compared symlinks, duplicate module keys, null, embedded NUL, BOM and invalid bytes. All matched on macOS.
- The final 11 alternating timed pairs gave 35.22 vs 35.04 ms for a custom Projectiles manifest. An additional 60 measured pairs after two warmup pairs per case used the original Projectiles project, seed 7 and workers 0. Old vs new median wall time in ms was 9.993 vs 9.992 for setup, 33.070 vs 33.070 for four seconds of play and 7.692 vs 7.694 for a missing replay. The replay difference was +0.02%. These process timings show no material change. No Windows execution or float timing for this change.

Next remove further native host policy while preserving custom C/C++ modules. The legacy Lua comparison path remains until equivalent interpreter coverage is verified.
