# Medical SDK · stage 9 · institutions and research

Branch feature/medical_sdk. Integration base fd0a521e6, including origin/main 41cf5f3b6. Owner review follows the stage 8 handoff in medical-patient.md. No tests until all four parts have been developed.

- HOSPITAL uses BuildingStructureGraph for rooms and vertical connections, nav::Mesh for horizontal traversal and explicit mobility envelopes. Compare a closed door with a usable bypass and a disconnected destination.
- FLOW runs deterministic ECS arrivals, priority queues, shift availability, transport and evacuation. Check conservation and exclusive resource tickets through Reservations. Reuse CROWD for occupancy.
- SIMULATION LAB compares ten authored layouts with one recorded arrival stream per seed, heat maps, statistics and export. Include the 1000-agent profiling target.
- SYNTHETIC consumes one completed tick, with varied cameras, people, light and occluders. Cross-check joint projections, gaze, tracks, visibility, RGB, depth, normals, masks, IDs and PNG/EXR/JSON/COCO products.

Expose through the optional module, Modeling workspace and project-bound preview operation. Keep project documents local and examples synthetic. Capture native and web evidence before acceptance.

## Native planning checkpoint

Registration 1c167b941. Source f1f6e69c53a375bf15a3a858f68a3d72a26a5eb5.
CMakeLists.txt, apps/editor/core/AnatomyAtlasOps.cpp, tools/medical-sdk/Hospital.h, Hospital.cpp, HospitalExample.cpp, Facility.h, FacilityFlow.h, FacilityFlow.cpp and SimulationLab.cpp in that directory. Test sources in tests/modeling/hospital.cpp and tests/modeling/anatomy_atlas_mcp.py.

Authoring projection with four-metre bays. Building route policy filters access and each horizontal step queries NavMesh. Timed transit uses the reservations owner and priority-ordered CROWD slots. No claim of collision-checked movement or code-compliant accessibility. The local ECS replay is regenerated from the document. A comparison reuses a single arrival journal for each seed across ten alternative service locations or custom layouts.

No builds or tests run, per the stage-wide deferral. Pending native SYNTHETIC capture, Studio views, export, documentation and complete acceptance. Revisit resource transport and the first 32 sampled tracks during capture integration.

## Stage 9 acceptance

Implementation a647e1c03e3fb25f05285d2f8ed08fb188ff649f following checkpoint 8adc41563. Test execution began after all four parts were developed.

- HOSPITAL. The accessible path takes 20 seconds over three legs. Closing lower-front forces another route. Closure and clearance checks distinguish stairs, wheelchairs and stretchers. Invalid room geometry is rejected.
- FLOW. The test separates boarding priority on the exclusive ten-second lift from a five-second service queue. It checks shift starts, interrupted visits, evacuation and cancellation. The ledger checks the balance of exclusive tickets on every tick. A peak of 1000 simultaneous arrivals produced 999 waiting. The initial priority test had assumed the service time governed both queues. After isolating them, both assertions passed.
- SIMULATION LAB. Ten distinct imaging locations consume identical arrivals within each of two paired runs. The native test compares input journals, heat map sizes and population and resource totals and repeats the entire experiment. Reports include the source schedules, per-run results and room occupancy.
- SYNTHETIC. One completed tick supplies the VIVID figures, poses, gaze, sampled trajectories, camera and attachments. The frame includes all active positions on the requested floor up to the documented cap. The independent decoder checked PNG and EXR samples against COCO landmarks and a second projection calculation within 0.01 pixels. The close-up fixture had 11 visible points and 564 person pixels. Occlusion, appearance, lighting, movement and rejected inputs are covered.

## Verification and scope

See docs/evidence/medical-hospital-host.txt and docs/evidence/medical-hospital-mac.json with its companion log. Rebuilt Studio and repeated the five-tab WKWebView exercise in a fixture project with the module installed. Minimum field separation was 8 px at 1180, 300 and 240 px. Chrome downloaded frame-6.json. Native WebView downloads remain unverified. MCP returns all files inline. Focused CTest 4/4 and LENS 8/8 including Metal with AIVERSE_LENS_METAL_VALIDATE=1. The localized site build produced 747 pages across nine languages, including verified plugin links and checksum.

The simulator models room transitions without physical crowd collision. Transport return is estimated. Rendered figures use reference VIVID meshes and the CPU projection path, with at most 64 people per floor per frame. The headless load test makes no FPS claim. Educational use only. Separate physical actuator validation from stage 7 remains open.

The clean revision passed 44/44 CTest and 320/320 web tests, catalog checks, MCP audits, UBSan probes and base distribution isolation. One Python bundle test skipped when the default local dist directory was absent. Repeated with the actual build-volume build using AIVERSE_STUDIO_WEB_DIST="$B/ui/apps/studio-web/dist" python3.12 -B -m unittest discover -s tools/studio -p "test_*.py" and all 55 passed in 0.047 seconds.

## Distribution

https://github.com/chromealex/AIVERSE/releases/tag/plugin-medical-sdk-v1.5.0 targets a647e1c03e3fb25f05285d2f8ed08fb188ff649f. macOS arm64, ad hoc signed, no notarization. Archive 8326802 bytes, SHA-256 c3957b330c637e8bc5c6309afd2a5156afd6d980659972b205246800091c44d8. Verified GitHub asset digest. In an isolated profile, the manager from 337736b34 installed 1.4.0, refreshed against GitHub, downloaded 1.5.0, reported no further update and removed it. Latest engine release stayed v3.2.0.

Next step for MAIN is the merged-tree Mac quick gate, squash and site deployment. This delivery changes feature/medical_sdk only.

## Stage 9 implementation paths

- CMakeLists.txt
- apps/editor/core/AnatomyAtlasOps.cpp
- apps/studio-web/src/medical-sdk/HospitalLab.css
- apps/studio-web/src/medical-sdk/HospitalLab.tsx
- apps/studio-web/src/medical-sdk/entry.tsx
- apps/studio-web/tests/hospitalLab.tsx
- docs/agent-handoffs/medical-hospital.md
- docs/agents/feature-policy.json
- docs/devlog/entries/2026-12-03-world-medical-hospital.json
- docs/devlog/media/2026-12-03-world-medical-hospital/capture.png
- docs/devlog/media/2026-12-03-world-medical-hospital/compare.png
- docs/devlog/media/2026-12-03-world-medical-hospital/flow.png
- docs/devlog/media/2026-12-03-world-medical-hospital/route.png
- docs/devlog/systems.json
- docs/evidence/medical-hospital-host.txt
- docs/features/hospital-flow.json
- docs/features/hospital.json
- docs/features/medical-synthetic.json
- docs/features/simulation-lab.json
- docs/handoff/studio-html5/medical-hospital.md
- docs/medical-hospital.md
- docs/medical-sdk-plan.md
- docs/medical-sdk-plugin.md
- skills/visuals/aiverse-modeling/SKILL.md
- tests/modeling/anatomy_atlas_mcp.py
- tests/modeling/hospital.cpp
- tests/modeling/hospital_capture.py
- tools/medical-sdk/Facility.h
- tools/medical-sdk/FacilityFlow.cpp
- tools/medical-sdk/FacilityFlow.h
- tools/medical-sdk/Hospital.cpp
- tools/medical-sdk/Hospital.h
- tools/medical-sdk/HospitalExample.cpp
- tools/medical-sdk/SimulationLab.cpp
- tools/medical-sdk/Synthetic.cpp
- tools/medical-sdk/catalog.json
- tools/medical-sdk/package.py
- tools/modeling/ProjectionSamples.h
- tools/modeling/VolumeRenderer.cpp

## 2026-12-04 · Medical SDK 1.5.2 publication

Source 0d048431d61055d2d458b84ac48098eeb3657620 on feature/medical_sdk. Release https://github.com/chromealex/AIVERSE/releases/tag/plugin-medical-sdk-v1.5.2 published with --latest=false. GitHub tag checked against HEAD. Engine latest remained v3.2.0.

- Updated tools/medical-sdk/package.py, tools/medical-sdk/catalog.json and docs/medical-sdk-plugin.md. The panel includes current-project model and face binding in Virtual Patient. The native module matched the 1.5.1 ZIP byte for byte and passed codesign --verify --strict. Ad hoc, macOS arm64 only. Requires compatible Studio for full preset support.
- npm run build:medical and npm run test:human passed (28/28). Python 3.12 tests/studio_plugin_manager.py and tests/medical_plugin.py with debug/aiversemcp, portrait-v151/medical.module and ui/apps/studio-web/medical-dist passed. The invalid panel.css fixture was rejected as expected.
- $BUILD_VOLUME/AIVERSE-builds/medical-sdk/medical-v152/MedicalSDK-macOS-arm64.zip, 8328927 bytes, SHA-256 7f14c2992f6a177e8d23ce279d1302214a0ca7529d45dc59bedc83740ce7ee7b. Clean local install, removal and update passed. Ran tools/medical-sdk/manager.py --json from the previous tag in an isolated profile. Installed 1.5.1, refreshed GitHub, updated to 1.5.2, compared installed panel.js to the build and removed successfully.
- No Studio release, engine merge, new character library or real hospital connection. Continue the separate Hospital SDK planning from this baseline.
