# Android startup diagnostics

Use the engine and its matching Android template and UI assets together. Release builds include recovery. No new endpoint, SDK, permission or game script is required. After explicit analytics consent via the privacy service, the engine forwards events through the configured analytics providers. Until then it holds a bounded list in memory. Refusal clears the queue and removes the checkpoint. The journal lives in app-private storage outside the save profile.

## Reading a launch

Group `startup_stage` by the analytics installation and `launch` (a run token, not a player ID). Sort by `step_index`, not delivery time. `elapsed_ms` is monotonic time since platform startup. Consent may release earlier records together. Events stop after 48 records or 120 seconds. Check the original game events separately.

| Stage | Meaning |
| --- | --- |
| launch, resumed, surface_ready, first_present | Native loop, foreground, GLES surface, first successful presentation including splash |
| rules, renderer, view, effects, audio, interface | Completed boot work. The detail field gives CPU wall time in ms for the step |
| ui_script | Beginning of the UI script, inside interface setup |
| screen_load, screen_open, screen_ready | Root document requested, entering its open callback, callback returned. The screen field is the UI document ID |
| screen_render, screen_drawn, screen_present | Entered the UI renderer, emitted UI geometry, then completed presentation. This does not guarantee visibility through another overlay |
| screen_error, screen_retry, screen_empty | Root load or callback failed, retry requested, or renderer emitted no geometry. Retry detail starts at 1 |
| long_frame, input_stall | A completed frame took at least one second (detail in ms), or the watchdog finished queued events (detail is their count) |
| paused, surface_lost, low_memory | Android lifecycle or memory notification |
| egl_failed, egl_terminal, gpu_exit, loop_exit | EGL error code in detail, unrecoverable context or exhausted budget, unhealthy Vulkan device, or other loop exit |

For a funnel from opening the game to an introduction, compare the entry screen's presentation with the next root's load, open and presentation. A missing game event after a successful presentation warrants checking analytics and event ordering. A missing next screen load can also indicate a script waiting for input, a timer, or a pause.

At the next consented launch, `startup_previous` contains the last persisted checkpoint of the earlier run and its original launch token. Join it to that earlier run. Android 11+ supplies a numeric ApplicationExitInfo reason when history matches the recorded PID. Zero means unknown. A checkpoint alone does not establish a crash. A player who never relaunches cannot send this follow-up. Missing events alone cannot distinguish offline delivery, a user leaving, or process death. No local paths, raw exceptions, screen arguments or process IDs are forwarded.

## Recovery limits

A failed root transition gets three retries at 0.25, 0.5 and 1 second of update time. A newer transition cancels old work. A persistent failure emits screenError and returns to the configured entry or the engine menu. Keep open callbacks idempotent. Side effects already committed by a game cannot be rolled back by the engine.

GLES retains the context on recoverable surface failures, with three retries and a budget reset on presentation. A lost context cannot reuse existing GPU handles. The host records the terminal failure and exits without unsafe GPU teardown. The input watchdog releases stalled input but cannot unblock a driver or native lifecycle callback. The linked-program cache falls back to source if rejected. Full-sized single UI pictures can share the live splash texture on the same thread and device. An alpha conversion in the UI shader handles straight-alpha samples. Downscaled images and sheets keep separate storage.

GPU-TWIN: exempt — platform control, file I/O and GPU handle lifetime. SIMD: exempt — no new bulk CPU computation. Use `bash tests/android_startup_checks.sh` for focused checks. On a device compare a fresh test package with a second run, inject a failing UI hook, background and resume it, then check journal recovery. Use an offline test provider to keep QA traffic out of production.
