# Platform roadmap reconciliation, 2026-12-04

Revision e54a05af3b7cd55b20d23cdc6e638dbafa56f455 changed docs/devlog/systems.json only.
Base e8e8e48f2c93cfda8af62a6ada90a49a2344bb5e. No runtime, package or save changes.

Compared the following files to the tested platform integration 0b1ac9cf5 with git diff --exit-code.
No differences in engine/gfx/gl/GfxGL.cpp, engine/platform/web/PlatformWeb.cpp,
apps/client/GameClient.cpp, tools/aiversebuild/main.cpp, tools/perf/android-bench.sh or CMakePresets.json.
Reviewed docs/features manifests and docs/evidence/aiv298-platform-f045f4e0b.log.txt
for web-gpu-name, web-touch-at-start, web-frame-upload-gl-errors, ios-minimum,
android-bench-windows and aiversebuild-android-job-limit. Four prior browser probes
covered desktop, hybrid, mobile and masked renderer. iOS evidence concerns deployment
target generation, not device execution. Android build and benchmark evidence comes
from the integration records. No fresh physical device run. Leave Android shutdown,
WebGL resource recovery and Linux EGL tracking open.

Here bash -n tools/perf/android-bench.sh and git diff --check passed.
tools/site/build.py check returned 122 entries with zero errors. Four site_web_demos
tests passed. Next run Mac quick for this tree, squash on unchanged main, deploy
and verify both roadmap languages and the web demo.
