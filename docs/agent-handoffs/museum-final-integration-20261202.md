# Museum integration, 2 December 2026

Integration base 2adb8c5f3. The museum/final source branch and its staged history remain intact.

* 258c3335d translated exhibit signs, narrowed foliage shadow filtering and made the normal Mac launcher start the walk. The earlier configuration reached its first interactive frame in 96.6 s. Two visits after streaming changes took 43.0 and 29.3 s (OS cache was not cleared). A later walk with both atrium light sets took 39.4 and 32.9 s.
* 00011f871 fixed the Metal hardware reflection shader. Metal full tracing succeeded on Apple M3 Ultra.
* 3031b85c9 added local wall-slot lighting, closed shared-edge misses in shadow intersections and fixed MSVC compilation. Lighting GPU reference passed 15 cases.
* cec7b2653 added endpoint-based tubes and followed the ramp rail with short chords. Fixed-camera captures are in docs/evidence/museum-final-20261202.
* cc5c6384f repaired the shared audit entry points and the live scene lighting MCP test fixture.
* fac449aec attached 57 additional tube sources to seven rooms, preserving the existing GI ceiling emitters. For Hall 6 the same Metal camera 17, time 2, warmup 16 and 30 samples produced range-before.jpg and range-after.jpg. The generated recipe includes the six sources in switch range and streaming cell hall-range. The unchanged scene has 32 baked lights and 5,102 Luma shadow triangles.
* Studio Metal lighting subsequently found a duplicate shader variable in native assisted AO. The parameter binding and the shortened prefix ray now have separate names.

Final acceptance requires the merged-tree Mac quick gate, Windows packaging / Direct3D, and strict shared API manifest validation.

## Range and audio follow-up

80a901b74 uses the real arms material as a stand-only draw filter. The held model retains its whole rig. A native walk at the stand loaded all three GLBs. Two non-repeated E events entered the normal platform callback, picked up the item, and returned it. The ECS reported two station actions. rack-returned.jpg shows the presented frame after return. Reach is local to the stand and the shooting-side floor zone. The visitor can read the action prompt without aiming at the centre of the mat.

e8055fc84 adds six short CC0 recordings in demos/museum/audio and copies them into generated museum packages. At 48 kHz, the native stereo mixer measured peaks of 0.221 / 0.259 for pickup / putdown, 0.187 / 0.175 for switch on / off, and 0.514 for shots. Volume, distance and pitch ranges are in audio/actions.json. The two range asset/content CTests also passed with all three GLBs available. The first Mac quick run after the registry corrections completed 590 tests with 6 skips and 0 failures. The final code has its own gate.

## Shared owner verification

The shared API CTest receipt is museum-main-api-20261202.json. A separate native Studio and Metal receipt records real Post FX panel interactions, CPU raster checks and the additive blending image test. Mac native Studio lighting also passed its document/undo/persistence and Metal tests after the AO shader name fix. Windows Direct3D acceptance completed successfully on e8055fc84 (https://github.com/chromealex/AIVERSE/actions/runs/46904040015). The temporary workflow setting was restored to disabled_manually.
