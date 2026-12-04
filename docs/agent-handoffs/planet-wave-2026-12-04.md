## 2026-12-04 Planetary swell

Implementation 9c37bbed06978c1c0ba1e075dcfcc329b168b153 on ee432de232fdc455bdf3cc0719c80b1cd3a0ccd1.
Body-local NEREID phase and amplitude drive ocean displacement, normals and naval placement.
No serialization or dependency changes. Existing waves now move the visible ocean.
Calm default, ground clamp and independent cosmetic detail remain. Coarse meshes
interpolate point heights. No additional pitch, roll or drag solver.

Mac Debug game view and RTS pose build and test passed. NEREID sphere tests passed
including pause and rollback. Metal compiled 48 variants and verified 240 heights.
Release Studio --planet-current passed including waves, sibling preservation and undo.
Headless Chrome WebGL 2 with SwiftShader passed cold and repeat at desktop and mobile sizes,
10 samples each within 0.06 mm. First mobile pause screenshot was taken before paint.
After waiting for animation frames both pause captures matched. Site build 729 pages,
122 entries, brandbook test, four web demo tests and skill checks passed. Other
platforms untested. Next record reproducible checks, run full Mac quick, squash
only a passing tree, then verify Pages.

Changed files

apps/studio-native/tests/StudioSessionTests.cpp
demos/planet-swell/README.md
demos/planet-swell/check.cjs
demos/planet-swell/web/build.sh
demos/planet-swell/web/index.html
demos/planet-swell/web/swell.cpp
demos/planet-swell/web/viewer.js
docs/agent-handoffs/planet-wave-initial-2026-12-04.md
docs/agents/feature-policy.json
docs/devlog/entries/2026-12-04-planets-swell.json
docs/devlog/media/2026-12-04-planets-swell/wave-270.jpg
docs/devlog/media/2026-12-04-planets-swell/wave-90.jpg
docs/devlog/systems.json
docs/features/planet-wave-sync.json
docs/planets.md
engine/render/NereidWaveShaders.h
engine/view/game/GamePlanetRender.cpp
engine/view/game/GamePlanetRender.h
engine/view/game/GamePlanetShaders.h
engine/view/game/GamePlanetView.cpp
engine/view/game/GameView.cpp
engine/view/game/GameView.h
engine/world/nereid/NereidSphereSwell.h
engine/world/nereid/NereidSwellFrame.h
site/manifest.json
skills/world/aiverse-planets/SKILL.md
tests/bake/metal_variants.mm
tests/ecs_nereid_sphere_water_test.cpp
tests/rts_authored_pose_test.cpp

### 2026-12-04 Compatibility check

At a84c17bfb the first compliance run requested a refresh of the structure
appearance manifest because the shared GameView.h changed. Rebuilt aiverse_tests.
structure_upgrade_appearance_projects_only_active_production passed all six checks.
Updated docs/features/structure-upgrade-appearance.json and recorded
docs/evidence/planet-wave-upgrade-20261204.json and its log. No change to
upgrade selection. Next rerun compliance and the full Mac quick suite.
