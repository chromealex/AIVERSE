# Virtual Patient · Medical SDK 1.4.0

Branch feature/medical_sdk. Base 57471a128b481f871412f6c7634516550d5de82c after syncing origin/main. Registration 9f7747d8d458197291079633b3b6bb70c85e0f45. Tested implementation 4d592d2d255217a32f7632a8d1c456ba2e3cad29.

## VIVID revision in progress

Reuse project Character Creator looks, generator and portraits. Bind to case by name. Keep the anatomical surface in NEURON only. Verify after completing the revision.

## Acceptance

- 8.1 PULSE. Integer network with simultaneous updates, signed gains, delays, clamps and recorded external deltas. Ten restores (including reordered dictionary keys) reproduce the reference trajectory through tick 80. WKWebView restored the 47 samples from tick 34. The adapter consumes recorded inputs, without invoking an external model during replay.
- 8.2 NEURON. Directed first arrival at atlas structures. The reference produced brain 4, cord 16, heart 31 and lung.L 39. Reverse reachability, a cycle and unknown keys were checked. The viewer projects structure bounds through the atlas camera, with an animated signal and schedule. Paths illustrate a graph, not physiological conduction.
- 8.3 VIRTUAL PATIENT. Immutable fictional facts, author-selected responses, trust and memory via Narrative choices and replay. VITAL emotion and rig pose, audio::Clip, Lip Sync and VIVID jaw samples. Synthetic PCM reproduced 50 samples. A local 2.6085 s speech fixture round-tripped 20868 mono samples and the browser started playback offline. Text speech requires a matching local OS voice. No acoustic or phoneme accuracy claims. The portrait is a shaded teaching mesh with approximate expressions.
- 8.4 CLINICAL SCENARIOS. GraphCanvas, editable replies, directed choices, facts and teacher criteria. Replay and TIMEBRANCH share a strict input prefix, with a choice journal independent of game-world snapshots. The same interview scored 5/5 and 0/5. New case, undo, exam, fork, comparison and reopening were exercised. Local practice hides author controls during an exam. It does not prevent a file owner from reading the rubric.

## Verification

After all four implementations, fixed type errors, corrected the build target, normalized compact geometry arrays, repaired checkpoint comparison after WKWebView key reordering and repeated the packaged UI tests following portrait and overlay improvements. See docs/evidence/medical-patient-host.txt, docs/evidence/medical-patient-mac.json and docs/evidence/medical-patient-mac.log.txt. All six tabs at widths 1180, 300 and 240 CSS px with an 8 px minimum control gap. Screenshots in Chrome with the installed extension and native MCP. WKWebView used a dev harness and packaged plugin in an isolated test profile. 35/35 native, 320/320 web, 55 Studio Python tests with one skipped.

## Distribution

Initial candidate withheld pending VIVID integration. Local archive SHA-256 e3880ea6f3ed3993376eb163aefccd2b56ccea8c6ce5d1a5e9291da28252d283.

Stage 9 starts with the HOSPITAL ownership review. MAIN owns the merged-tree Mac quick gate, squash and site deployment. No main changes. The separate physical actuator bench for stage 7 remains open.

## Implementation paths
- CMakeLists.txt
- apps/editor/core/AnatomyAtlasOps.cpp
- apps/studio-web/src/graphs/inspectorView.ts
- apps/studio-web/src/medical-sdk/CaseEditor.tsx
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
- docs/features/clinical-scenarios.json
- docs/features/neuron.json
- docs/features/pulse.json
- docs/features/virtual-patient.json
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
