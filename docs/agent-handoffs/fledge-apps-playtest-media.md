# Playtest when optional files cannot be written
Apps, claude/project-thread-85kgdi.
Implementation 48bceadab4.


Follow runPlaytest in apps/headless/main.cpp. First generate frames
and a replay. On a second observed run put directories in place of
the two PNG files and the replay file. Require unchanged checksum,
published run JSON and the reproduction command without a saved
replay claim.

The previous float executable returned 2 and wrote no report on the
second run. The rebuilt float executable and both deterministic
executables completed it. Both original native runners and the
standalone binaries returned 0 and omitted the replay field.
The deterministic CLI suite passed on arm64 and x86_64.
This fixture covers failed optional writes, not disk exhaustion.
