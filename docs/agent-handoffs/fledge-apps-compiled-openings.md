# Compiled headless acceptance on arm64

Implementation 19968d4906.

Base 062f52001c, 31.3% switched and 57.4% written.
The deterministic CMake runner built after 25ea834762 passed the five
headless CTests. test fledge_headless_openings verified 32/32 installed
and fixture projects with NEMI_VISION=check against headless-tick20.txt.
The same Python test passed 32/32 on the wizard build. It checks the
printed checksum, simulation rate, checkpoint and unconditional final row.

With the native runner from the corrected branch, skirmish seed 7 agreed
over 300 ticks, 22 commands and 15 checkpoints at 3c15a646098c2951.
The four script templates, voxel (f8aa890c3015822c), five actor templates
and shared triggerlab passed their cross-run suites with differential
vision. Community host and battle CLI passed CTest. UDP ping and TCP
control passed the separate loopback test. Server linked. A netbot
rebuild saw an unfinished import, then a clean 6d7c698ffc build passed.
No editor, MSVC or cross-build claim.

The full tests/checksums/check.sh ran all 96 pairs, exit 1. All three
lua_lab seeds match. All 93 other final sums differ from baseline.txt,
the same set already documented in fledge-apps-match-rules.md before
the standard rule port. Since b6cbc31330 only the three lua_lab lines
were refreshed. No historical sums were modified.

Direct comparisons with the current native program matched every logged
checkpoint for ambersands seed 1 (506 game seconds, 412 commands,
9009f909e1ae5857) and boss_arena seed 1 (61 seconds, 17 commands,
6dec93a461a6f92d). The old file alone cannot prove parity on the
other 91 differences. Next compare those against contemporary native
runs and retain a separate report.
