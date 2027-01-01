# Strategy demo v4 for the project headless runner

Implementation c1f4242c18.

Compared `examples/native/strategy/Definitions.h`, `Strategy.cpp`, `Probe.cpp`, `libraries/include/nemilib/strategy/Persistence.h` and the C++ rule kit adapters at `865a0a4798` on `codex/nemi-dec29-port`. Last reported progress 31.3% moved and 57.5% written.

The acceptance project in `tests/libraries/strategy_native.py` is the installed Skirmish template with the rules entry `"nativeModules":[{"id":"strategy_demo","command":32768,"config":{"rate":1}}]`. Its project installer is `examples/native/strategy/project_native.fdg`. Pass it to `tools/fledge/build_battle.py` with `--app headless --native examples/native/strategy/project_native.fdg`, or point the explicit standalone CMake configuration at this native directory. The generic project registry and AUTO selection stay unchanged.

- `game/strategy_demo.fdg` installs the typed version-4 module through `native_system.encoded`. Its ordered tick and command access share one current slot, including after a restore.
- `game/strategy_state.fdg` supplies the example definitions and command numbers to the existing room, turn, card stack, rhythm, zone, factory, puzzle machine, push puzzle, growth and bignum modules. The setup draw is the simulation stream with the one-based offset from Strategy.cpp.
- `game/strategy_wire.fdg` implements the ten revision-1 archives, including the NativeBytes tag, sorted map entries and optional reward and rhythm fields. The generic projection owner already sorts and hashes this field order and rejects noncanonical candidate data before commit. No separate checksum implementation is needed.

## Results

A temporary C++ reference was linked on the build volume using the prepared `mac` headless link command with its existing libraries and main, compiling the original Strategy.cpp and the Build.cmake registrar for strategy_demo version 4 with the headless flags plus the library include directory. It excludes the separate admission and session hosts. A standalone Fledge headless was built with the installer above.

With seed 3, 20 Hz, a 12-second limit and a five-second save, the reference and Fledge produced identical 283-byte checkpoint logs, 152129-byte saves and 14988-byte bot sidecars. Tick 100 was `7b44b8fb7e67385f`. Both cross-loads and both uninterrupted runs reached tick 240 with checksum `4897042b5c5d3b07` and 18 commands. This run preceded the final empty-offer and sorted-claim admission guards.

`tests/fledge/modules/strategy_demo_test.fdg` passed 5/5 fixed and 5/5 float with `fledge test --interpret --filter "strategy demo"` after those guards. The first parser and type checks caught a postfix increment and an invalid byte cast, corrected before testing. The tests cover bad rates, malformed revisions, trailing data, empty offers, in-memory rollback, the native sequence of 24 command ticks and the mid-reaction save and restore. The next 200 steps compare complete module projections on both restored states. Those steps exercise the module directly, whereas Probe.cpp advances two entire simulations.

The integration run with seed 7 also matched for 300 ticks and 22 commands, including replay exchange and cross-loading at checksum `297f5c122bf2d30c`. Both binary comparisons preceded the final authorization and atomicity review. The interpreter checks above include those changes.

The review matched the definitions and the ten archive layouts to the original files, including optional fields and sorted claims. Actions 1 and 5–13 require player one, 2 and 3 allow either player, and 4 also checks the active turn. Card resolution commits a candidate only after all guard updates succeed. Command access stays declared even if the command is absent. Decimal rates use the active Real conversion before truncation.

`Strategy.cpp` and `Definitions.h` are ready for their callers to move. Repeat the binary comparisons after rebuilding with the final guards. The library admission and session acceptance hosts in `AdmissionConsumer.cpp` and `SessionProbe.cpp` remain separate. No migration of those hosts, removal of C++ or automatic selection is claimed.
