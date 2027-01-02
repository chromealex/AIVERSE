# Standalone headless runner

2026-12-29. The runner uses the headless CLI in `b241baf42e`. Last branch measurement from `python3 tools/fledge/progress.py` was 31.3% moved and 55.4% written.

## Entry and build

```sh
python3 tools/fledge/build_battle.py --app headless "$BUILD_ROOT/headless-cli/nemi_headless"
python3 tests/tools/fledge_headless_test.py "$BUILD_ROOT/headless-cli/nemi_headless"
```

`apps/headless/fledge/main.fdg` supplies binary file access to `game/headless_cli.fdg`. The latter runs the match and owns the text and exit status. The entry point sends nonempty replies to the corresponding streams with a final newline. The stderr writer is the same symbol from the pinned standard CLI as in the battle command.

The default project is `skirmish`. Following `engine/platform/TemplatesDir.h` and `engine/core/UserData.h`, the host checks `NEMI_TEMPLATES_DIR`, local templates, `NEMI_PACKAGES_HOME` and then current or legacy packages under the user's home. This standalone build has no CMake-configured template path.

`tools/fledge/build_battle.py` still defaults to battle. Both commands use the same pinned compiler check and staged locked fetch. Only battle needs the socket and native call adapters. For headless the builder obtains the CMake engine version with `tools/release/release_assets.py version` and writes the engine and compiler part of the build ID into a temporary Fledge module. The runner adds OS, architecture and number mode using the names in `Replay::currentBuildId`. The compiler field names the Fledge compiler that built this executable. C++ and CMake are unchanged.

## Offline check

`tests/tools/fledge_headless_test.py` creates a temporary two-seat project with a composed rules file, two halls and no scripts. Its template location and all paths in the replay are relative. It checks setup without stepping, quiet mode, the checksum log's repeated final row, per-tick timings, binary save and bot sidecar, resume, replay verification, modified included rules and a truncated replay.

On macOS arm64 the ordinary build with Fledge 1.0.0 (`daf7494932`) found all 13 packages locally. The first shell wrapper failed when assigning a read-only shell variable after compilation. The compiler reported success and the executable passed the offline test. The final project uses a structure object and asserts that each player has one building. The match saved at tick 40 and finished at tick 60 with checksum `1632ef13df07a022` both uninterrupted and after loading. Playback reported 60 ticks, 0 commands and 3 checkpoints. Both bad inputs returned 2 and diagnostics on stderr. A rebuild with the default battle selection passed both of its offline games. The pinned formatter passed for the new entry point. The headless executable and source changes passed a scan for private path prefixes.

No live network, packaged template, optimized build, native headless binary or non-Mac target was tested. The standalone command supports the operations of `game/headless_cli.fdg`. The native runner remains necessary for the other modes. Check integration with compiled game scripts and a native replay before changing packaging.
