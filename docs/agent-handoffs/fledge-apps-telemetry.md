# fledge-apps, stage 28: reports from players' devices

Owner: apps. Branch `claude/project-thread-cysi54`, after docs/agent-handoffs/fledge-apps-tools.md, target `6.0.0`.

`engine/fledge/telemetry.fdg` counts frame times, writes the reports of schema 1, reads the file of a crash, gives crashes their key
and takes paths out of texts. `TelemetryReport.cpp` only calls it. Consent, the queue of files and sending stay in `Telemetry.cpp`:
they need the files and the HTTP of the platform.

Old and new C++ calls on random texts, crashes and intervals, 4 seeds, 781398 checks: 40 differ, the looked at ones all as written under
"Differences" in docs/fledge/apps.md (cut letters, negative zero).

Before and now for one call (Linux container, GCC, -O3, while the machine was building):

| Part | C++ before | Fledge | How often |
|---|---|---|---|
| Report of an interval | 6.3 us | 2.0 us | every 5 minutes |
| Count one frame | 3 ns | 19 ns | each frame |
| Percentile | 88 ns | 117 ns | for a report |
| Text without paths | 152 ns | 247 ns | inside of reports in Fledge, else in tests |
| Read a crash of 30 places | 3.2 us | 5.3 us | once after a crash |
| Report of a crash | 12.9 us | 15.1 us | once after a crash |
| Key of a crash | 0.35 us | 0.70 us | tests only |

The small calls lose to the border between C++ and Fledge (about 15 ns), which goes when the host of the client is Fledge. The reading
of a crash is slower itself. Both are far below what a frame could show, but they are slower than before.

Checks: `fledge test` of the file, tests/services/DeviceTelemetry.cpp (built by hand on Linux), tests/telemetry_server_test.py pass.
NOT RUN: Android, iOS, web, Windows, macOS; a real server.

Next step: replays of effects in `apps/editor/core/SpectraGraphOps.cpp`.
