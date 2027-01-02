# Compiled project ticks in standalone Fledge

Base `d434559b69` on `6.0.0`, plans `4b8642df04` and `947494b7e3`, implementation `8d0f2bd1e6`.

## Boundary

The project installer now calls a declared four-word C ABI tick when generated with --fledge --compiled-tick-symbol. Fledge retains the ECS system, parameters, command hooks, save validation and the independent editable tick. Regeneration retains the symbol in single and split installers. docs/native-modules.md includes a Pulse walkthrough. No Lua or C++ engine host is needed by these projects.

Only explicitly trusted source may be passed as NEMI_FLEDGE_COMPILED_BINDINGS. A first build linked the provider only in the final executable. Fledge failed on the missing symbol while building its own host executable. Program.cmake now builds a compiler-side shared library too. tools/fledge/build_battle.py adds a link declaration in the staged copy only. The compiler loads this library during the build, so static initializers can run. The final executable contains the provider and has no dependency on that temporary library. The interpreter retains its own separate API.

## Checks

- tests/agent_bridge/test_native_module.py passed 18 tests. tests/tools/fledge_compiled_selection.py covers relative paths, directories, symlink substitution before and after configure, invalid lists and generator expressions, missing installer, kit, disabled runner and absent checkout. An initial missing-compiler test found the ambient compiler as designed, then passed with an explicitly nonexistent checkout.
- fledge_headless_native_dir.py, fledge_headless_data.py, fledge_headless_default.cmake and three source kit tests passed (generated installers, interpreter and bound project). All three selected CTests passed (fledge_headless_auto, fledge_compiled_selection, fledge_headless_default).
- tests/tools/fledge_compiled_extension.py uses Pulse v1 from tests/livepatch/generated/PulseModule.cpp in the original `257968fad3` runner. The C and C++ variants each witnessed the call at tick 0 with period 7, amount 98304 and counter 0. Checked byte-identical saves and logs, cross-replay, fresh and in-place restores and invalid period. The C++ provider also exercised the standard library. The VM build ran the C provider, detected a doubled Fledge tick at step 1 and replayed the recorded edit. The unmodified interpreter matched the compiled provider for 18000 ticks with --require-twins. The standalone executables did not export the provider symbol.
- Deterministic Release, macOS arm64, seed 5. Over 24 permutations with zero workers, the median simulation time for 18000 ticks was 33 ms on C++ and 16 ms each on pure Fledge, C and C++ providers. All checkpoint logs matched, ending at 555d4a6652f634a8. Elapsed times including startup were 49.015, 21.782, 21.897 and 21.818 ms respectively.
- With interpreter support, tools/fledge/headless_speed.py passed 12 pairs with one worker, 18000 ticks. Original vs compiled C provider 1.340 vs 0.278 us per step, p95 3 vs 1 us, loop 32.5 vs 16 ms. A separate 12 rotations measured 33 / 16 / 19 ms on original / compiled / active Fledge script and elapsed 49.888 / 25.119 / 28.217 ms. Activating a script records the edit and gives a distinct replay checksum c2d89ca162440af5. The 2400-tick save and cross-replay fixture gave 20.34 vs 10.67 ms elapsed over 21 pairs.

## Limits

No support for cross builds or offline kits with this provider. No Windows, Linux, float or full repository run here. Native factories taking GameCore, Simulation or World still require native integration. Next migrate their remaining lifecycle and state access to Fledge. No C++ engine removal in this stage.

`python3 tools/fledge/progress.py` reports 673575 of 981936 native lines remaining, 31.4% switched and 59.8% written.
