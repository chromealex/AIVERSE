# Medical SDK motion · stage 5, feature/medical_sdk

Base 2651b936d, registration 58fe7d5649ec14ee0279c4ef0f01c3feb2ed7b5e, tested implementation 22b591a28e0c514f744b220f286ade101011d41a. VIVID presentation in the optional plugin. SENSOR, BODY TRACKING, KINETICA, BODY MIRROR and MULTI SENSOR share one recording, the existing TimeSeries, MotionWeave IK, atlas and inspector renderer. No device callbacks in replay.

## Verification

See docs/evidence/medical-motion-mac.json, docs/evidence/medical-motion-mac.log.txt and docs/evidence/medical-motion-host.txt. On macOS arm64, the filtered run-tests.sh suite passed 26/26, Studio web 320/320, Studio Python ran 55 with one skip. The rebuilt studio_session target also passed separately in 42.61 seconds. MCP tools 499 clean and 501 installed. The site generated 747 pages in nine languages. Verified localized ZIP URLs, checksum, credits and torso cutaway. Chrome screenshots at 390 and 1360 CSS pixels. No site deployment.

The first experimental manual link crashed. The original module could collide with host unit definitions. The final CMake module exports only _aiverseMedicalV1 on Mac (nm -gU). Tested the installed package with the original host and rebuilt Studio. The first panel test found a negative gap. Reflow and margins restored 8 px. Import is asynchronous, so the test waits for frame zero before timing Play. Two WKWebView runs during compilation missed the three-second playback deadline. One instrumented repeat passed (103 ms), then the unchanged test passed twice in separate processes (81 and 53 ms to observed advance, 112 and 115 ms analysis). Cause of the two timeouts remains unconfirmed. These measurements are local playback only. The raised arm uses blended skin and an axillary fold in the BodyParts3D rest space. A crease can remain near the shoulder, especially at oblique angles.

The first branch audit flagged five missing simulation traits for the shared engine/core/PhysicalUnits.h change. All five manifests now declare the core scope with native, persistence and headless test evidence. No separate simulation loop is introduced.

## Distribution and next steps

https://github.com/chromealex/AIVERSE/releases/tag/plugin-medical-sdk-v1.1.0 · 7333399 bytes, SHA-256 f91baa01caf471a0d9353fa154a49c06fd52a9d8252befec82c88f5ed351b32c. AIVERSE 3.2.0 retained Latest. In a new profile the manager from 79cea48c8 refreshed from GitHub, found the update for installed 1.0.0, downloaded and verified 1.1.0, reported 1.1.0 installed and removed it cleanly. Mac Apple Silicon, ad hoc signed, no notarization.

Physical sensor acceptance remains open. Only decoded landmarks and numeric samples were exercised. Raw camera inference and proprietary acquisition need upstream adapters. No usable camera or measurement hardware was identified. Check units, orientation, drift, calibration and end-to-end latency per instrument. Educational visualization only. Before integration MAIN runs the merged-tree Mac quick gate, squash and site publication from clean main. See docs/medical-motion.md and docs/medical-sdk-plan.md for the next stage.

## Implementation files
- CMakeLists.txt
- apps/editor/core/AnatomyAtlasOps.cpp
- apps/studio-web/src/medical-sdk/MotionLab.css
- apps/studio-web/src/medical-sdk/MotionLab.tsx
- apps/studio-web/src/medical-sdk/entry.tsx
- apps/studio-web/src/panels/AnatomySurfaces.ts
- apps/studio-web/src/panels/TimeSeriesView.tsx
- apps/studio-web/tests/motionLab.tsx
- docs/agent-handoffs/medical-motion.md
- docs/agents/feature-policy.json
- docs/devlog/entries/2026-12-03-build-medical-sdk-plugin.json
- docs/devlog/entries/2026-12-03-vivid-medical-motion.json
- docs/devlog/media/2026-12-03-build-studio-plugin-manager/medical-cutaway.png
- docs/devlog/media/2026-12-03-build-studio-plugin-manager/plugins-mobile.png
- docs/devlog/media/2026-12-03-build-studio-plugin-manager/plugins-site.png
- docs/devlog/media/2026-12-03-vivid-medical-motion/shoulder.png
- docs/devlog/systems.json
- docs/evidence/medical-motion-host.txt
- docs/features/body-mirror.json
- docs/features/body-tracking.json
- docs/features/kinetica.json
- docs/features/multi-sensor.json
- docs/features/sensor.json
- docs/handoff/studio-html5/medical-motion.md
- docs/medical-motion.md
- docs/medical-sdk-plan.md
- docs/medical-sdk-plugin.md
- engine/core/PhysicalUnits.h
- site/manifest.json
- skills/visuals/aiverse-modeling/SKILL.md
- tests/modeling/anatomy_atlas_mcp.py
- tests/modeling/medical_motion.cpp
- tests/physical_units_test.cpp
- tests/studio_plugin_site.py
- tools/medical-sdk/Motion.cpp
- tools/medical-sdk/Motion.h
- tools/medical-sdk/Sensors.cpp
- tools/medical-sdk/catalog.json
- tools/medical-sdk/package.py
- tools/site/render.py
