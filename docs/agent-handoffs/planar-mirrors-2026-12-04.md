# Mirror capture acceptance • 2026-12-04

Base efd334e9a632d43490e911fcd32b0e64d8dd811c. Reproduced twice on Metal:
the capture requested on frame 6 could read frame 7, which deliberately rejects
the mirror pass. Adreno GLES read frame 6 and passed. Keep failure, recovery
and color checks independent. Compare the same 960x540 fixture on both devices.

## 2026-12-04 • Stable capture phases

66c456e0220a526db3598f4748897334b79c0599. Paths: tests/render/planar_mirror.cpp,
docs/devlog/systems.json, docs/features/planar-mirrors.json,
docs/agents/feature-policy.json and this note. Before changes an external EGL
host ran mirror unit and wall on/off on Adreno 610 (red 0.78/0.05/0.04 vs
0.05/0.05/0.05). Metal twice sampled the disabled pass, produced no off image,
and returned zero via AppKit. Keep frame 7 refusal, request after frame 8
recovery, switch off only after capture and assert completion at shutdown.
No engine, ABI or project change. Post-change checks deferred at user request.
Next rerun wall pair on both devices, compare images and close the manifest.
