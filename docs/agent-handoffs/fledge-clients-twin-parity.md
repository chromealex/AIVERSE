# Shared Lua parity command policy

Base `57c21db0d6`. Implementation `88465700d8`. Last reading before integration was 31.3% switched and 58.4% written. No files move to Ready.

## Scope

Compared apps/headless/main.cpp luaTwinParity and engine/livepatch/LuaTwinParity.h. Both standalone and compatibility runners now use game/twin_parity.fdg for manifest defaults, map override, the CLI coverage requirement, signed seed, output prefix, JSON and exit status. The compatibility host passes the nativeModules subdocument through the Fledge declaration filter before setup. Standalone already has validated entries after setup. An empty id is reserved for an ABI failure and is never a requested module id.

Only luaTwinParity changed in the C++ application. It retains native file composition, findLuaTwins, native Simulation factories, independent bot lifetimes and runLuaTwinParity, so compiled project modules and actual Lua are still compared. The standalone runner continues to compare the Fledge implementations. Host strings are copied before the next game library call. The extra C ABI marshalling increases the compatibility wrapper by four lines even as policy moves to Fledge.

## Verification

The compiler rejected a trailing use line. The one new import is now at the end of the import block and all exports are appended. Fledge 1.0.0 (7e23e18aa9) checked nemi_game_fdg.fdg. Tests headless_twins, twin_parity, income_twin_cap, twin_sort and twin_sequence passed 24/24 fixed and 24/24 float. Temporary copies prefixed test names to select just these tests.

Used generate.make_one to emit the fixed game library in an isolated directory and built the new tests/fledge/compare/twin_parity.cpp against it. The ARM64 ABI test passed. Both compatibility applications used the same game object, Income factory and existing native libraries with the compatibility target disabled for standalone Fledge. The changed translation units used -O0. The first compilation of the extracted prior main needed the apps/headless include directory for ActorRunner.h. Rebuilt with the same includes on both sides.

Compared return code, stdout and stderr byte for byte for ten Income cases. Missing source, original with required coverage, unsigned maximum seed, explicit map, empty source, invalid tick, scalar divergence, array divergence, runtime error and zero ticks all matched. Alternating the two programs on the original project for 42 ticks and seed 37 gave median whole-process timings of 59.10 ms before and 52.90 ms after, five measured pairs following a warmup. Timing varied across launches and includes filesystem and startup. JSON, privacy and diff checks passed.

## Integration

Regenerate nemi_game_fdg with tools/fledge/generate.py before building the compatibility target. No generated files are included in this branch. Native ABI execution here covered fixed only. Repeat it with the combined generated library in both number modes. The native driver still depends on project-specific factories and Lua. This stage does not switch the entire compatibility executable.
