# Universal offline kit checks

Base 69119fccd8, plan 1891293ee1, code b4fb4a3f7f. Last shared measurement was 31.4% switched and 58.6% written.

`apps/headless/fledge/UniversalKit.cmake` accepts exactly arm64 and x86_64 on macOS, in either order. Include after Default.cmake and call `nemi_universal_kit(pair)` from the offline kit branch. It returns an empty result on refusal or the two directories in arm64, x86_64 order with one `_nemi_kit_verify` command for the build dependency and CTest. The caller must propagate both to the program target and keep that check ahead of compilation.

The function reuses the ordinary distribution lookup, pins, project admission and native factory guard. An explicit single kit, external installer, project rules override or unsupported build cannot supply an implicit pair. A local architecture binding is confined to the function. At configure and build time the same command validates the two manifests independently, then compares their verified inventories except program.c. This permits different replay architecture IDs while requiring identical shared codecs, headers and licenses. No runtime source, compiler, host gate or release package changed.

`Kit.test_universal_distribution` in `tests/tools/fledge_headless_kit.py` passed on macOS. It generated two distinct small programs with the existing compiler double, then moved the compiler aside. One CMake cache exercised a missing and a crossed pin, a valid but different runtime, changes preserving timestamps in each program, manifest and pin, reversed and invalid CPU lists, explicit kit and checkout settings, numeric mode, rules, protection, hot reload and a project installer. Real universal compilation and the top-level Default, Program and Runtime wiring are separate integration checks.

Final focused run on the designated volume used `python3 -B tests/tools/fledge_headless_kit.py Kit.test_universal_distribution Kit.test_offline_distribution Kit.test_distribution_target`. All 3 passed in 258.635 s, including the existing single-architecture selection and explicit creation/verification tests. No failures on the final matrix.
