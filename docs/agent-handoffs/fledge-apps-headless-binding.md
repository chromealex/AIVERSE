# Headless project rules through CMake

Implementation eaa9047ae2.

Base `3b536cb6d0`. The stage extends the opt-in Fledge headless target.
The native C++ target remains the reference for deterministic playback.

## Build and run

Use the pinned compiler and a configured external build directory. Here
`FLEDGE_SOURCE` names the checkout containing `target/release/fledge`.

```sh
cmake -S . -B "$BUILD_ROOT/headless-build" \
  -DNEMI_FLEDGE_HEADLESS=ON -DNEMI_FLEDGE_SOURCE="$FLEDGE_SOURCE" \
  -DNEMI_CONTENT_DIR:PATH="$PWD/tests/checksums/games/lua_lab" \
  -DNEMI_FLEDGE_RULES:FILEPATH="$PWD/tests/fledge/rules/lab_rules.fdg"
cmake --build "$BUILD_ROOT/headless-build" --target nemi_headless -j4
ctest --test-dir "$BUILD_ROOT/headless-build" --output-on-failure \
  -R '^fledge_headless_(default|cli|binding)$'
python3 -B tests/tools/fledge_headless_binding.py \
  "$BUILD_ROOT/headless-build/nemi_headless" "$BUILD_ROOT/mac/nemi_headless"
```

Pass `--project tests/checksums/games/lua_lab` when running the executable.
The build selects a compiled registration module for the project. It leaves
the CLI default unchanged. Empty `NEMI_FLEDGE_RULES` selects the generic host.

## Dependencies and checks

- `apps/headless/fledge/Program.cmake` supplies both builder flags together.
  The selected module, game document, rules document and Lua sources under
  scripts (including libraries) are build dependencies. A digest of the input
  paths in the build tree invalidates stale Make output when a binding is
  changed or removed. The deterministic lab configuration registers the
  additional CTest only for that fixture and module pair.
- `tools/fledge/build_battle.py` resolves the rules document for both CMake
  and staging. The project path is a separate argument. Commented JSON,
  the default rules filename and a custom relative path use the same parser.
  Manual checks covered BOM, comments, spaces, fallback, traversal and
  symlinks outside the project. `tests/tools/fledge_headless_rules_test.py` passed.
- `tests/tools/fledge_headless_binding.py` compares the ten per-second rows
  and repeated end row of the native checksum log. With the optional native
  executable it also exchanges saves and replays in both directions. The
  temporary project copy rejects a changed grid library and a changed script
  order with exit status 2. Source fixtures stay untouched.

On deterministic macOS the bound build passed all three CTests. With seed 1
at 20 Hz the C++ and Fledge runs produced 26 commands, checksum
`3018a27294671583` at the save on tick 100 and `d26e09df573458e6` on
tick 200. Both directions passed for saves and replays. No float or
cross-platform parity claim. Next, check equivalent bindings in additional
projects with compiled rule modules before extending their CTest coverage.

## Return to the default build

Reconfigured the same build with `-UNEMI_CONTENT_DIR -UNEMI_FLEDGE_RULES`.
The cache returned to skirmish with an empty rules path and Fledge headless
enabled. Make regenerated the C file. The default and CLI tests passed 2/2,
the conditional test disappeared, and launching the unbound lab returned
status 2 for missing compiled scripts. The apps manifest check passed.
Port progress at this stage was 31.3% switched and 55.5% written.
