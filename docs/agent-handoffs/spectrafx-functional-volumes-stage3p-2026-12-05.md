# Stage 3P — screen-space quality policy

Branch: feature/spectrafx-functional-volumes-20261204.
Source/fixture head: 44608ef86ce17195dfc7a3223ff1626f768c7e0d.
New engine/fx/SpectraFunctionalScreenQuality.h and
tests/spectrafx_functional_screen_quality_test.h; updated
SpectraGpuVolumeRenderer.h, functional_fire_preview.cpp, existing fixture,
feature manifest and roadmap.

Optional camera-local projected AABB extent policy, 32/96/240px tier
thresholds and 15% caller-owned hysteresis. Smoothstep budget curve
rounded to integer steps. Explicit mobile preset 16..64 primary and
<=2 shadow samples, caller caps win. Handles orthographic, perspective
and camera-relative PostFrame. Functional/Hybrid submission uses it;
hybrid projection includes gas/backtrace union; gas-only unchanged.
No GPU record or uniform layout change. Policy disabled by default.
Caller must provide independent state per effect/view for hysteresis.
No true fractional noise/part blending or GPU-measured hardware selection.

Verification: exact final policy/test/preview blob hashes checked. Local
standalone C++17 minimal dependency subset build with -Wall -Wextra -Werror,
8212 assertions PASS. Native fixture source updated, not executed.
CPU 128x160 stills and 8 zoom positions at t=2.1, yaw .3; mobile decisions:
242.425 px tier3/64/2; 80.8083 px tier1/29/1; 30.3031 px tier0/18/1
(primary/shadow counts). Stateless zoom animation; no GPU capture.
Source HEAD had no push or PR workflow runs when checked.
Full build/CTest, MSL/GLSL, GPU/Studio/GLES/A05s NOT RUN; no FPS claim.
No merge/publish. Next: native shader and hybrid validation, continuous
detail filtering/transition, measured GPU timing controller, graph/scene
integration. Visual acceptance not claimed.
