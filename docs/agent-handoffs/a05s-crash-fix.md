# a05s crash fix — handoff

Commit: a28fd96957 (branch fix/a05s-crash-dec05, from origin/main 827c558e2e).

## Finding
Job 09-a05s-stage3 (branch APK de444ea131 = main 105678afe2): 01 built both APKs, then every launch in 04, 03, 05
and 08 crashed (crash=2, no PerfLog window; last line `[loading] map=... types=5/12`), on GLES and Vulkan.
The job's digest looked in the wrong run folder (branch runs are named `<script>-<branch>`), so no backtrace
was captured.

## Suspect and change
Stage 3 (Vulkan mobile GLSL path) changes nothing on GLES. Stage 2's resolution rung (edc2b7dafd) had never run
on a device. On a weak GPU every tier starts at its floor, so the first slow load window can trigger the resolution
step, which resizes the window buffers in the middle of the map load. The client now enables the rung only with
`AIVERSE_RESOLUTION_GOVERNOR=1` (GameClient::startMatch). The governor logic and its test are unchanged.

## Tests
Container: `g++ -fsyntax-only apps/client/GameClient.cpp` clean. Device: job 09-a05s-crash (01 skirmish on this branch,
then 04, with logcat crash lines: `F DEBUG`, backtrace, Abort message, FATAL). NOT RUN yet.

## Next
If 04 still crashes, the printed backtrace names the real cause (then also check main merges since 503b384e4d).
