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

## Windows test isolation

[Main MSVC](https://github.com/chromealex/AIVERSE/actions/runs/51028766569/job/157547100877)
failed online_backend on initial worker count and library_mesh_fracture
at 46.1923 ms against 45 ms. Commit
4bb282525858e3291113aeff9f5a232d74c5be04 assigns CTest RUN_SERIAL
to those two tests only on Windows in CMakeLists.txt. A minimal CMake
configuration using the two actual blocks verified both properties with
WIN32 on and neither with it off. No threshold or assertion changed.
The focused native checks above passed again at this commit.
[CI rerun](https://github.com/chromealex/AIVERSE/actions/runs/51065743129)
supersedes the earlier branch dispatch. Check Windows before integration.
