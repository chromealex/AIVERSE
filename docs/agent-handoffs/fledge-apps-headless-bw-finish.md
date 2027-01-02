# Compiled Twin Valleys match completion

Implementation f643780c55.

Compared games/bunker-wars/tests/BwAITests.inc bwai_matches_finish
against the deterministic Fledge macOS arm64 runner with the project's
installer and AI policy. The script reads command types from RTRP v3,
checks the 24,000 tick limit, requires more than ten sends per game and
at least one upgrade and skill across the set. It replays every match
and compares every checkpoint after loading a 12-second save.

| Profiles | Ticks | Sends | Upgrades | Skills | Final checksum |
| --- | ---: | ---: | ---: | ---: | --- |
| normal / normal | 4241 | 74 | 7 | 7 | 2d55c6b7333854c9 |
| expert / easy | 2451 | 173 | 12 | 11 | c6812c204bfd8135 |
| hard / bishop | 1481 | 78 | 8 | 2 | bef721816859f942 |
| ashley / expert | 1961 | 132 | 5 | 9 | ca05915066cb6406 |

All four passed with seed 3. The first parser draft missed the trailing
numeric-mode byte. The ensuing Bishop restoration failure is covered by
fledge-apps-bishop-restore.md. Preparation of the four original projects,
including the custom profile, passed separately with --self-test.

These numbers are observations from Fledge. No C++ full match was run.
Retain the two-program check for an independent compatible reference.
