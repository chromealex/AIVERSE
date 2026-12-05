# Medical SDK 0.3 — time-series

2026-12-03 · feature/medical_sdk · 70d83ccac1882ee6dea7ab7d3b2392eb3e41abef.
Follow coordinate-frames-initial.md. One capability under the physics roadmap.
Exact delivery scope in docs/features/time-series.json. Use Fixed interpolation and units,
host-owned streams and a read-only Workspace projection shared by MCP and Simulation Profiler.
Acceptance: two clocks, independent rates, explicit gaps, round-trip and synchronized playback.
No remote device or filesystem access. Testing deferred by request until development is complete.
Next implement API, presentation, docs and test sources before running checks.

## 2026-12-03 · stage 0 verification

Branch feature/medical_sdk, registration 3f3f1ca0b7771c2595863b1a59f10c3a70e09e9e,
implementation and tested SHA cda05e181c7eb5b23be7079a48b07216ac6a0d0c.
Exact files listed in docs/features/time-series.json. The two earlier foundation manifests
reference the fresh combined run to keep the branch evidence current.

engine/core/TimeSeries.h defines host-owned series::Recording, Channel, Sample and Reading.
One deterministic time axis, optional Fixed samples and bounded interpolation. Independent
source offsets, explicit missing markers, no extrapolation. AITS1 exchange format v1 is
opt-in and unrelated to existing ECS saves. See docs/time-series.md for limits.
apps/editor/core/TimeSeriesPreview.h and Workspace.cpp serve time_series_preview,
apps/studio-native/StudioTools.h exposes read-only discovery. The existing profiler
uses that same native op. No project mutations or external services. Exact raw text
remains authoritative, chart values are approximate. No automatic recovery of drift.
3.2.0 candidate: synchronized traces with missing-data intervals in Simulation Profiler.

After implementation, macOS arm64 AppleClang 17, B=$BUILD_VOLUME/AIVERSE-builds/medical-sdk,
TMPDIR=$B/tmp/, CLANG_MODULE_CACHE_PATH=$B/modules. The initial standalone Vite copy missed
relative branding/type-block paths and jsonc-parser. Recreated the source layout on the build volume
and installed the declared jsonc-parser 3.3.1 there. The initial component run exposed a
malformed native result caused by chaining Json::set. Fixed nested output, added a UI
guard and repeated checks. No project dependency changes.

Reused the Debug CMake tree. Configure with
`cmake -S . -B "$B/debug" -DAIVERSE_BUILD_STUDIO_HTML5=ON -DAIVERSE_STUDIO_WEB_DIST="$B/ui/apps/studio-web/dist"`.
Build with `cmake --build "$B/debug" --target aiverse_time_series_test aiversemcp aiverse_studio_session_tests aiverse_studio --parallel 12`.
Exact commands and digest for the clean verification are in docs/evidence/time-series-mac.json.
docs/evidence/time-series-mac.log.txt records unified CTest 5/5, including native StudioSession
read-only projection and stale-project refusal, live stdio MCP import/export and error handling,
and all three core modules. Runner summary at $B/debug/test-reports/20261203-124026-44255/summary.txt.
Optimized NDEBUG UBSan passed all three foundations. 1003 replay positions, 65536 samples,
4-point frame history restore and 30 unit symbols covered. Registry discovery matched 496
operations. Skill and library catalogs, site check, TypeScript and Vite build passed.
319 web tests passed. Python Studio contracts ran 55 with one skip. Vite reports a large bundle.
Browser evidence in docs/devlog/media/2026-12-03-physics-time-series/{series,dock}.png.
Playwright Chrome used the real TimeSeriesView with an isolated C++ projection adapter.
Checked the common cursor, interpolation, pause at a gap, rewind and retention on invalid import.
A 240px browser viewport hit the existing app shell minimum width. The actual 240px dock in a
wide shell fit both traces and controls without horizontal panel overflow.

Native host PASS. The full aiverse_studio target linked on macOS arm64. The first
--dev launch passed a directory and AppKit opened the file-selection alert before
WebKit navigation. That run timed out. Retried with an explicit Fixture.aiverse in
a private skirmish copy, isolated preferences, AIVERSE_FILE_ASSOC=off and Vite on
127.0.0.1:4173. The actual Studio WKWebView loaded SimulationProfilerPanel in the
development harness. Native studio.snapshot supplied the fixture path. studio.ops
reported time_series_preview as read-only. Load example produced two traces via
studio.op, playback reached Missing, Pause held that state and Rewind restored
Recorded. See docs/evidence/time-series-wkwebview.txt. The packaged shell and
other platforms were not interactively tested. CI and merged-tree Mac quick NOT RUN.
Next step outside stage 0 is registration of 1.1 MEASURE. No stage 1 code here.

## Evidence refresh · 2026-12-03

Strict verification correctly rejected cda05e181 after the required additional Studio
handoff in docs/handoff/studio-html5. Re-ran all checks against clean commit
4b494bf1c3f70dd8ab39fef0bc1df1a734ffa846. The first repeat hit the existing
studio_session local agent fixture timeout ("Local agent did not finish" in
StudioSessionTests.cpp). Evidence retained at $B/failed-124908 and
$B/debug/test-reports/20261203-124908-53348. No code or timeout changes.
Repeat PASS 5/5 including studio_session in 35.17 s, summary at
$B/debug/test-reports/20261203-124932-54142/summary.txt. The report ID contains
"serial" for the single build job requested. The no-build CTest runner retained
its default two workers. The timeout cause is not proven.
Final reports docs/evidence/time-series-stage-zero-serial.json and .log.txt cover
all three manifests, native and web checks and replay the previously saved WKWebView
status. The live WKWebView check was performed separately as described above.
