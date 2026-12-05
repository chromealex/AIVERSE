# Virtual Patient · Medical SDK 1.4.0

Branch feature/medical_sdk. Base 57471a128b481f871412f6c7634516550d5de82c after syncing origin/main. Registration 9f7747d8d458197291079633b3b6bb70c85e0f45. Initial implementation 4d592d2d255217a32f7632a8d1c456ba2e3cad29, handoff 32253e4cb. Tested VIVID revision 292d091e9c2d4bcc662c8cc2ccc80e4488c0860b.

## Acceptance

- 8.1 PULSE. Integer network with simultaneous updates, signed gains, delays, clamps and recorded external deltas. Ten restores (including reordered dictionary keys) reproduce the reference trajectory through tick 80. WKWebView restored the 47 samples from tick 34. The adapter consumes recorded inputs, without invoking an external model during replay.
- 8.2 NEURON. Directed first arrival at atlas structures. The reference produced brain 4, cord 16, heart 31 and lung.L 39. Reverse reachability, a cycle and unknown keys were checked. The viewer projects structure bounds through the atlas camera, with an animated signal and schedule. Paths illustrate a graph, not physiological conduction.
- 8.3 VIRTUAL PATIENT. Immutable fictional facts, author-selected responses, trust and memory via Narrative choices and replay. VITAL emotion and rig pose, audio::Clip, Lip Sync and VIVID jaw samples. Synthetic PCM reproduced 50 samples. A local 2.6085 s speech fixture round-tripped 20868 mono samples and the browser started playback offline. Text speech requires a matching local OS voice. No acoustic or phoneme accuracy claims. Character uses native VIVID appearance settings, face blending, project models, Metal preview and named look captures. The sample is a still Metal render. Cases with a locally captured character support live preview and authored expressions. VIVID talk uses a viseme cycle, not per-frame PCM weights. Fear falls back to idle. The archive contains no third-party meshes.
- 8.4 CLINICAL SCENARIOS. GraphCanvas, editable replies, directed choices, facts and teacher criteria. Replay and TIMEBRANCH share a strict input prefix, with a choice journal independent of game-world snapshots. The same interview scored 5/5 and 0/5. New case, undo, exam, fork, comparison and reopening were exercised. Local practice hides author controls during an exam. It does not prevent a file owner from reading the rubric.

## Verification

After all four implementations, fixed type errors, corrected the build target, normalized compact geometry arrays, repaired checkpoint comparison after WKWebView key reordering and repeated the packaged UI tests following portrait and overlay improvements. See docs/evidence/medical-patient-vivid-host.txt, docs/evidence/medical-patient-vivid-mac.json and docs/evidence/medical-patient-vivid-mac.log.txt. All seven tabs at widths 1180, 300 and 240 CSS px with an 8 px minimum control gap. Screenshots in Chrome with the installed extension and native MCP. WKWebView used a dev harness and packaged plugin in an isolated test profile. 35/35 native, 320/320 web and 55 Studio Python tests with one skipped. Site generated 747 pages in 9 languages. Native Ada fixture passed runtimeReady in both editor and interview. Inspected the saved portrait in docs/evidence/medical-patient-vivid.png. Initial full-body framing corrected by waiting for the native first frame. Confirmed smile after a choice. No sustained frame-rate or phoneme accuracy claim.

## Distribution

https://github.com/chromealex/AIVERSE/releases/tag/plugin-medical-sdk-v1.4.0 targets the tested implementation. Apple Silicon only, ad hoc signed and not notarized. Archive 7942415 bytes, SHA-256 f13610b672efba2f71469ba4d8584a2438759efa058a863be8e96cf5903e852f. GitHub digest matched. The original manager at 57471a128 detected the update, downloaded and installed 1.4.0 over 1.3.0 and removed it from an isolated profile. Latest engine release remains v3.2.0.

Stage 9 starts with the HOSPITAL ownership review. MAIN owns the merged-tree Mac quick gate, squash and site deployment. No main changes. The separate physical actuator bench for stage 7 remains open.

## Implementation paths
- CMakeLists.txt
- apps/editor/core/AnatomyAtlasOps.cpp
- apps/studio-web/medical.config.ts
- apps/studio-web/src/medical-sdk/CaseEditor.tsx
- apps/studio-web/src/medical-sdk/PatientCharacter.tsx
- apps/studio-web/src/medical-sdk/PatientLab.css
- apps/studio-web/src/medical-sdk/PatientLab.tsx
- apps/studio-web/src/medical-sdk/PatientView.tsx
- apps/studio-web/src/medical-sdk/entry.tsx
- apps/studio-web/tests/patientLab.tsx
- docs/agent-handoffs/medical-patient.md
- docs/agents/feature-policy.json
- docs/devlog/entries/2026-12-03-vivid-medical-patient.json
- docs/devlog/media/2026-12-03-vivid-medical-patient/graph.png
- docs/devlog/media/2026-12-03-vivid-medical-patient/map.png
- docs/devlog/media/2026-12-03-vivid-medical-patient/sample.png
- docs/devlog/systems.json
- docs/evidence/medical-patient-host.txt
- docs/evidence/medical-patient-mac.json
- docs/evidence/medical-patient-mac.log.txt
- docs/evidence/medical-patient-vivid-host.txt
- docs/evidence/medical-patient-vivid.png
- docs/features/adaptive-exercises.json
- docs/features/anima-rig.json
- docs/features/anima.json
- docs/features/annotate.json
- docs/features/atlas.json
- docs/features/body-mirror.json
- docs/features/body-tracking.json
- docs/features/checkpoint.json
- docs/features/chronos.json
- docs/features/clinical-scenarios.json
- docs/features/coordinate-frames.json
- docs/features/debrief.json
- docs/features/fusion.json
- docs/features/haptic.json
- docs/features/kinetica.json
- docs/features/measure.json
- docs/features/medical-import.json
- docs/features/medical-sdk-plugin.json
- docs/features/motion-compare.json
- docs/features/multi-sensor.json
- docs/features/neuron.json
- docs/features/physical-units.json
- docs/features/progress-replay.json
- docs/features/pulse.json
- docs/features/range-balance.json
- docs/features/section.json
- docs/features/segment.json
- docs/features/sensor.json
- docs/features/studio-plugin-manager.json
- docs/features/time-series.json
- docs/features/timebranch.json
- docs/features/tissue-materials.json
- docs/features/tissue.json
- docs/features/virtual-patient.json
- docs/features/vital.json
- docs/features/volume-renderer.json
- docs/features/volume.json
- docs/features/xray.json
- docs/handoff/studio-html5/medical-patient.md
- docs/medical-patient.md
- docs/medical-sdk-plan.md
- docs/medical-sdk-plugin.md
- docs/medical-soft-body.md
- engine/sim/ScenarioTimeline.cpp
- engine/sim/TimelinePrefix.h
- skills/visuals/aiverse-modeling/SKILL.md
- tests/modeling/anatomy_atlas_mcp.py
- tests/modeling/patient.cpp
- tools/medical-sdk/Patient.cpp
- tools/medical-sdk/Patient.h
- tools/medical-sdk/PatientFields.h
- tools/medical-sdk/PatientSignals.cpp
- tools/medical-sdk/catalog.json
- tools/medical-sdk/package.py
