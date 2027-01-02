# Pulse project version selection

Implementation 2b5d18ad69.

The two original tests/livepatch/generated PulseModule.cpp files share
factory name, state layout and version 1. Only the tick multiplier changes.
Forward NEMI_TEST_PULSE_V2 to the matching repository installer in the
standalone runner. The builder rejects this feature for any other installer.
Include compiler arguments in binding.key to invalidate Make outputs even
when source timestamps stay unchanged.

The first turn-based rebuild picked up a temporary twin_ranges_test.fdg
link while a module test ran concurrently. Make then stopped because the
link had gone away. Exclude *_test.fdg from both the top-level staged
sources and standalone dependency list. The staging test also checks that
ordinary module imports survive.

For each reference executable, compiled the corresponding generated C++
module and a NativeRegistrar into the existing native headless link command.
The Fledge build uses tests/tools/fledge_headless_targets, macOS arm64,
deterministic mode, NEMI_FLEDGE_HEADLESS=ON and the Pulse native directory.
No hot replacement of native libraries was tested.

Version 1 passed fledge_headless_pulse against both original twins.
The matching twin ran 300 ticks, the other diverged on tick 1.
The original native binary and Fledge produced identical simulation
saves and logs, with all checksums matching on cross-replay at 0..40.

Five staging cases passed, including the concurrent test import and
unrelated project feature rejection. Progress before integration was
31.3% switched and 57.5% written.

Reconfigured the same directory with NEMI_TEST_PULSE_V2=ON. Make
regenerated the program. The version 2 CTest and the second native
cross-replay also passed all 41 ticks, save and log checks. Next
check other custom installers before widening the default selection.
