# Android and inspection depth integration

Main 9ab57827cf already records the 0299a50d48 squash in #657.
Commit d93796f5900b62eebea58dcec2df337df88b5614 applies the remaining
5.1.0 changes through 339f4f4909 from #658, #659 and #660, keeps
the completed shadow roadmap row and regenerates docs/devlog/live.
Non-Android GfxGL builds allow the unused background parameter.
tools/flags/runtime_flags.json registers all three GLES environment settings.

On macOS, the native watchdog test passed, the pool test passed five runs
and the cascade and VSM suite passed. Renderer3D syntax passed with the
expected standalone pragma warning. See the d93796f590 reports under
docs/evidence. Runtime flags checked 384 entries and site check passed
337 entries. Device timings are from the two original Android handoffs.
No new physical device session was run. Long lifecycle waits and gamepad
release after queue draining remain outside this patch.

Next verify the merged-tree Mac quick and CI 51055689323 before integration.
