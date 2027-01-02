# Nemi port on macOS, 2026-12-29

Started at `a69bfb15fc` on `claude/project-thread-85kgdi`. Through
`7a6ade7b07` the branch has 674738 of 981565 original lines remaining,
237119 ready and 437619 still to write. `python3 tools/fledge/progress.py`
reports 31.3% moved, 55.4% written and 93.4% of shader lines moved.
The starting percentages were 31.2% and 55.4%. New modules alone do not
remove original callers. The remaining line count fell by 108.

## Toolchain and modules

Built the pinned Fledge 1.0.0 at `daf7494932` with Cargo release.
`fledge fetch --locked` in `engine/fledge` resolved all 13 packages.
The compiler change for box3d is pending upstream PRs 145, 148 and 149.
Do not update the pin or retire the native dependency yet.

The first `python3 tools/fledge/module_tests.py` run exited 1. The checkout
converted Fledge inputs and some recordings to CRLF. Corrected the checkout
and repository attributes. Of 771 invocations 712 passed and 59 needed a
repeat. Four explicit failures passed on repeat along with the new prompt
test. Of 55 discovered modules 18 passed, 18 had no tests (FDG0031) and 19
failed. See the [independent neural comparison](fledge-sim-neural-macos-arm64.md)
for the subsequent repair. Remaining groups include bake, capture, road view,
float quaternions and the two imported match_setup checks in float. There
was no clean rerun of the entire suite after integration.

## Native checks

The full Debug build with physics and cloth targeted x86_64 on macOS,
with -O0 -g0. It failed. Addressed the three observed direct build errors
in the Caverns link, Apple system language includes and libc++ vector bool
serialization. The working tree also picked up regenerated game code from
`98d45c0f62`. The initial build and CTest ran while fixes were being made.
These counts describe the first build directory, not a clean tip.

`ctest -j 10 --output-on-failure` ran for 2147.64 seconds. Of 1544 tests,
1190 passed, 5 skipped, 178 did not run, 167 failed normally, 3 terminated
abnormally and skill_library_isolation timed out. Missing programs also
caused Python failures. The place test failed after 473 seconds.
Rebuilt five affected targets, then repeated prompt_ecs, i18n_text,
fledge_locale_text, terraweave_caverns_streaming_test, fledge_metal_texts
and tool_playtest. All six passed. The separate crown graph regression
passed all three cases and the syntax check passed 1516 Metal texts.

The native headless executable subsequently linked. See [interop](fledge-apps-headless-interop.md)
for two-way checks with the standalone Fledge executable. The native battle
target still calls directControlBotCommand. Keep the existing default routes
until the remaining host modes and compiled rule factories are covered.
The standalone commands are documented in [apps](../fledge/apps.md).
Do not restore removed C++ match entry points as temporary wrappers.

## Next checks

Repeat the complete build and tests on the integrated branch when sufficient
build space is available. Investigate remaining platform-dependent sums
against the original implementations. Continue headless playtest and restore
verification before switching the CMake program. Review the upstream package
PRs again before resuming the physics step.

## Integrated selection

The module runner passed all 19 selected invocations on the new sources,
covering the nine battle modules, six headless modules, projectile_contacts,
scene_colliders, prompt_ecs and wall_loads. The longer River Valley run
with seed 7 lasted 2400 ticks. It issued 82 commands, trained 22 units,
built five structures and recorded 205 gather events. No attack took place.
The two 151181-byte saves at tick 1200, 15076-byte bot files and 2623-byte
logs agreed byte for byte. Playback passed 120 checkpoints in each direction.
Both resumed games and both uninterrupted games ended at e3ecb1b0cd5666b8.
