# Simulation Profiler · Time series

2026-12-03, feature/medical_sdk, cda05e181c7eb5b23be7079a48b07216ac6a0d0c.
The SimulationProfilerPanel hosts TimeSeriesView with the shared Studio UI controls,
responsive SVG traces and a project-keyed lifetime. UI samples are strictly the
time_series_preview projection through studio.op and expectedProject. No direct file
access, alternative interpolator, profiler clock, session mutation or map undo step.
Paste AITS1, import, inspect the common cursor, play, pause, rewind and copy the
canonical export. Load example is explicitly synthetic. A malformed import preserves
the previous recording. No device streams, arbitrary path picker or patient records.

Paths and exact native/web evidence in docs/features/time-series.json and
docs/evidence/time-series-mac.json. See docs/agent-handoffs/time-series-initial.md
for build commands, screenshots, host verification and limitations. The browser
component harness rendered real C++ output for widths 900 and 240 CSS pixels.
The first run exposed chained Json::set calls returning child objects. Corrected
the projection and added a response guard before accepting an import.

The macOS development WKWebView also ran the original profiler panel with the
actual native session and a copied fixture. Discovery, playback, missing data
and rewind passed. See docs/evidence/time-series-wkwebview.txt. Other platforms
and packaged-shell interaction are unverified. No new UI tokens or project writes.
