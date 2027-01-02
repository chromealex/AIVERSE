# Verified Skirmish samples in the Windows headless kit

Release 6.0.0, base 3de1f78862, plan b9e3655d2a, implementation b447e4c985. Source counts remain 31.4% switched and 59.8% written. This connects two existing Fledge implementations. The C++ samples remain available to native hosts.

## Scope

apps/headless/fledge/Default.cmake permits the pinned sample factories in examples/native/strategy and examples/native/libraries with an explicitly supplied generic win32 x86_64 deterministic kit. The factory hash guard runs before the kit check. A failed cross-target verification stops selection without retrying a project-specific installer. Copied factories, extra AI code and unrelated native modules stay outside this opt-in.

Build as in fledge-apps-mingw-host-compiler.md with the Release kit. For each sample use the same two arguments on both the AUTO C-only build and the desktop OFF reference build. The latter must compile the matching C++ registration.

```sh
cmake -S . -B "$BUILD" -DNEMI_CONTENT_DIR="$NEMI_TEMPLATES_DIR/skirmish" \
    -DNEMI_NATIVE_DIR="$PWD/examples/native/$FACTORY"
cmake --build "$BUILD" --target nemi_headless --parallel 2
python3 -B tests/tools/fledge_headless_mingw.py --kit "$KIT" --templates "$NEMI_TEMPLATES_DIR"
python3 -B tests/tools/fledge_mingw_compare.py --native "$CPP_EXE" --fledge "$FDG_EXE" \
    --templates "$NEMI_TEMPLATES_DIR" --factory "$FACTORY" --repeat 12
```

## Results

- Both AUTO executables matched the original generic kit executable byte for byte. The MinGW test used a private copy and confirmed the build and configure guards reject same-size edits with the old timestamp to project_native.fdg and each C++ owner. Restoring the files passed. A different game, extra project_ai.fdg and Pulse were refused.
- Compared separate Release C++ builds with Strategy.cpp and LibraryDemo.cpp against the corresponding Fledge builds under Wine 11. Seed 3, 240 ticks and 18 commands gave 4897042b5c5d3b07 for Strategy and 4fb75e29a24d3f31 for Libraries. Rate 37 changed Strategy to 928f3394db1eca64. The custom ability, aim and locomotion settings changed Libraries to 7c07fc0ba134d300. Both hosts matched on each case. The tests compared logs, reports, 40 restore ticks from tick 80, save bytes and AI state, bidirectional load and replay, and truncated save errors.
- Seed 7, one worker, 60 seconds and 46 commands produced 04a9647caa560ad5 for Strategy and 13291a526ad5b3f2 for Libraries on both hosts. Twelve alternating pairs after warmup measured the following medians. Wall time includes Wine. These are local results under translation.

| Sample | Wall ms C++ / Fledge | Loop ms C++ / Fledge | Mean tick µs C++ / Fledge | p95 µs C++ / Fledge |
| --- | --- | --- | --- | --- |
| Strategy | 3383.534 / 461.729 | 3052 / 252.5 | 2064.63 / 98.70 | 2457 / 136.5 |
| Libraries | 3710.407 / 559.824 | 3193 / 256.5 | 2300.72 / 96.02 | 2753.5 / 141 |

The first combined benchmark shell exited before producing results. The rerun checked each comparison exit status separately and passed both. Reran the original four Wine comparisons without timing, the CMake default test and the pinned checkout graph test. All passed.

Next move the remaining offline dispatch decisions in apps/headless/main.cpp into the existing Fledge option and report modules. Preserve ordering, parse errors and user-provided native registrations.
