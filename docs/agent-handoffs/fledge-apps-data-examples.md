# Data projects in headless AUTO
Apps, claude/project-thread-85kgdi.
Implementation 7a488f363e.


Standalone headless now handles the repository copies of projectiles,
world/picture-stones, world/streamed and meta/forwardtest by default
when deterministic and without a native directory. The explicit native
override, hot reload, protected build and platform guards remain.

tests/tools/fledge_headless_examples.py compared x86_64 macOS native
and standalone executables for seed 7 through four seconds. All three
projectile maps and the other three projects agreed on checksums,
save bytes at second two and bot sidecars where applicable. Each
program resumed the other program's saves to the expected digest.
Both requested a restore check at second one for eight subsequent ticks.

The CMake default and AUTO tests passed, including 16 new configurations
which change numeric mode, native directory and content path. A fresh
arm64 standalone executable selected by AUTO for the streamed world
passed CTest fledge_headless_examples. No float or protected switch.
Next compare projects with custom installers separately.
