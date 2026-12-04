# STRATA Galaxy A05s WebGL 2, 2026-12-04

Revision 3287ed2fdc2ac149482cceec7c7bb89b311c4612 on codex/strata-web-qa-dec04.
Static binary from 66e9ad6f9 (Wasm SHA256 62c4281a712d3d0133c43200e5f6026b63d97064e66556bd07021d3efa04b9b6).
Flight binary from e6bfa3149 (85fe0e529905811f80d8d559d25d412678b0dad1e9304f6b99e506b91ab2fd3e).
Built Release skirmish via aiversebuild --target web. Reused the exact
com.aiverse.strataaccept resource pack with the Loarre GLB (SHA256
e6771ed6004ea53ee58fb7a9d5389fdab92a2a2b53fd902f560a5b2ac4b36510).
Used Pack::read with hash verification and aiverse_strata_cook followed by
--check (CURRENT). PackWriter kept all original hashes except the scene
descriptor adding strata.cooked. Added two archive files. Updated the web
preload size and passed the engine's existing environment options via preRun.

Chrome 158, physical SM-A057F. Seed 3, River Valley map 0 in spectator mode.
Recorded the environment and four 300-frame windows per mode. The first
static interval is invalid in each run. Remaining averages off/on were
581.54/616.38 ms. Separate 900-frame flight plus 300 held frames yielded
677.58, 681.40, 624.51, 592.90 ms. Three phone captures visibly changed
viewpoint. Each enabled sample had one cooked source and zero fallbacks.
No native GLES/Vulkan rerun, identical cross-backend flight or peak-memory
claim. The previous fixed native camera is documented by accept-android.sh.
Default remains off. Debug CTest -R '^strata_' passed 18/18, Release
strata_debug_view passed. Site check passed 123 entries. Next record
repeat checks and run Mac quick. Profile portable submission before
considering a default change. No GPU parity gates or asset formats changed.

docs/devlog/systems.json
docs/evidence/strata-galaxy-web-20261204.jsonl
docs/features/strata-frame-diagnostics.json
docs/strata.md
