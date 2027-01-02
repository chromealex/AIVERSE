# Bot sidecar ownership in native and standalone headless

Base 46793075e0, implementation c56e37f29b, pin 7e23e18aa9. Last shared progress 31.3% switched, 58.4% written. Plan docs/fledge/apps.md, manifest docs/features/fledge-apps.json.

## Scope

apps/headless/main.cpp now uses nemi_game_fdg_bot_save and nemi_game_fdg_bot_load. The JSON, numeric keys, hex handling, slot traversal and error order live in engine/fledge/headless_bot_file.fdg. game/headless_save.fdg uses the same slot functions. Separating this small codec avoids importing the standalone match runner into the native library. Native glue adds two net lines while removing the C++ JSON and hex logic.

ComputerPlayerHost.cpp still owns typed stateIo validation and seat installation. Host strings carry explicit lengths and can contain NUL. The synchronous callback copies the decoded bytes and never lets a C++ exception cross the Fledge call. Reading still stops at the first failing bot in seat order. JSON failure goes to stderr, seat validation to stdout, and the optional load notice still precedes both.

As in the old C++ reader, missing files, absent or empty slots and unknown keys are ignored. Native controllers have no continuation API and read only numeric keys. Standalone controllers continue to validate continuation.<slot> before installation. Existing stream write behavior in the native host is unchanged. No change to snapshot verification, simulation serialization or replay processing.

## Checks

- Pinned check on nemi_game_fdg.fdg passed. A temporary static library containing just the two new exports decoded and re-encoded all 15,164 bytes of the original arm64 C++ Skirmish sidecar at second 8, seed 7. clang++ -fsyntax-only on apps/headless/main.cpp with its temporary export declarations and cached native flags passed.
- tests/fledge/modules/headless_save_test.fdg passed 4/4 per mode with filters sidecar and bot file, including the original native 1,356-byte fixture, fresh continuation, binary NULs, mixed errors and controller extensions. Initial fixture syntax used a block lambda and a byte cast unavailable in this compiler. Adjusted to a named function and a typed array. Short JSON objects use the existing single-line dump, unlike full-size seat archives.
- Updated tests/tools/fledge_headless_interop.py passed against the pre-change fixed native and standalone controls. It now checks reordered uppercase keys, an unknown slot and first error precedence across seats. Matched 300 ticks, 22 commands, 15 checkpoints and checksum 3c15a646098c2951.

## Integration

Regenerate both shared libraries, rebuild native and standalone, then repeat against the integrated binaries. Neither full build ran in this worktree.

```sh
python3 -B tests/tools/fledge_headless_interop.py "$NATIVE" "$STANDALONE" "$TEMPLATES/skirmish"
python3 -B tests/tools/fledge_headless_interop.py "$NATIVE_FLOAT" "$STANDALONE_FLOAT" "$TEMPLATES/skirmish" --numeric-mode float
```
