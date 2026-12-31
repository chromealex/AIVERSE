# Library demo v8 in standalone headless

Implementation b3b3e8a2b0 on cf3db29a52.

The Skirmish build with explicit examples/native/libraries discovers its
own project_native.fdg. AUTO checks all 16 factory files again at build
time. Other projects, edited sources and hot reload keep the native host.
The generic installer has no library_demo entry. Native exports, the OFF
host and C++ examples still use these files. AppConsumer and ToolkitConsumer
are outside this simulation and are not counted as ported.

The first complete build reproduced a missing maxIterations during a
second install in one process. Parse settings once for the startup consumers
and project individual sections from that row. The regression test requires
three successful restores. No compiler defect has been established.

Compared tests/tools/fledge_headless_libraries.py --native with the original
v8 C++ sources on arm64, running Fledge on arm64 and x86_64 in both numeric
modes. Seed 3 ran 240 ticks with load and replay. Seed 7 ran 300 ticks, 22
commands and 15 checkpoints with default settings and with custom cast,
cooldown and aim iterations. Logs, save and AI bytes, replay payloads,
rollback, error cases and cross-load agreed. Float rejects foreign replay
build IDs. Release x86_64 CTest passed 14/14 fixed and 11/11 float.
All 19 selected modules passed, as did catalog and gameplay schema checks.

Release arm64 against pre-switch 257968fad3, same v8 sources, Skirmish
seed 3 with workers 0. Alternated binaries, discarded one warmup, median
of eleven runs in ms. Checksums agreed for every pair.

| Mode | Game seconds | C++ sim | Fledge sim | C++ wall | Fledge wall |
| --- | ---: | ---: | ---: | ---: | ---: |
| fixed | 12 | 17 | 8 | 36.83 | 16.61 |
| fixed | 240 | 632 | 226 | 651.89 | 235.85 |
| float | 12 | 17 | 8 | 36.39 | 16.12 |
| float | 240 | 629 | 222 | 649.23 | 231.24 |

The mixed host at cf3db29a52 took 6783 ms fixed at 240 seconds. It is
not the baseline. Both builds in tests/libraries/native_consumer.py
succeeded, then cleanup failed with ENOTEMPTY and only .DS_Store remained.
tests/libraries/run.py compiled the headers and passed 82/82 tests,
then exited 1 with the same cleanup failure. Neither wrapper exited cleanly.

Progress 31.4% switched, 58.6% written, 405945 lines left to write
(668 fewer). Next check compiler-free installation with a matching
project kit before broadening AUTO beyond the pinned factory.
