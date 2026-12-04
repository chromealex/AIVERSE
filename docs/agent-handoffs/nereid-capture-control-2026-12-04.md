# NEREID controlled capture benchmark — 2026-12-04

Continued from 81dd31762fb8ead90d90aa0577251b06f2e780a8 on codex/nereid-fragment-profile-dec04, retaining the intervening CPU capture telemetry and lazy flow sampling changes. Plan 23b28ddbe2ae9785244c52f78f2214c26aa5de3a; implementation 9ef7a722a7b173b207af4e90144893d775aea2e3; fixed-time CLI restriction cc52d2c3deec85822cda0ee37aef68158e48236c.

## Implementation
Renderer3D exposes setNereidCaptureOnlyDiagnostic and per-render NereidCaptureControlStats. Default false. The capture-demand scan, water scene submission, opaque snapshot and fullscreen replay are unchanged. Only the main translucent NEREID draw loop skips water in diagnostic mode. Nonwater meshes are not skipped. Counts report actual successful encoded translucent water draws and replay-valid skipped packets, reset at each render. Opaque water and other water effects are outside the diagnostic. Not a new authoring setting or production quality mode. No shader, RHI, ECS, asset or persistence changes.

Renderbench --nereid-capture-only requires low profile, a stationary camera and explicit frozen time. Each sample reports the requested mode, existing actual opaque capture flag and drawn/skipped water counts. The optional --capture-control in tests/render/verify_nereid_ocean_lod.py launches dry, capture-only and full-ring variants for each of three cameras and each repeat, rotating order. All 30 rows in every launch must match the camera; every row must demonstrate the intended capture and water submission path, and the skipped/drawn counts must match across the two wet workloads. Missing GPU samples remain null. Whole-frame median timings and existing CPU section attribution are reported separately from the unchanged visual gate.

## Verification
- Inspected remote four-file implementation diff and read back code. 
- Ran a copied validate_capture_control and self_test_capture_control body in Python 3: PASS, including absent captures, wrong flag, unintended water draw, zero skips, mismatched counts, boolean counter, missing fields and unequal sample lengths. This is a standalone copied-function test, not a full checkout test.
- C++ compilation/link, full Python file self-test, renderbench dry/wet/control captures, real GPU timing, physical Galaxy A05s, compliance and Mac merged-tree quick gate: NOT RUN.
- The production frame delta is not a GPU pass timestamp. Capture-only still includes water CPU preparation and any other water-related effects. Whole-frame differences can include driver scheduling and shared GPU work. Existing GLES backend lacks scoped timer support; no false zero or GPU speedup claim. The diagnostic currently runs in renderbench, not the Android production app. Prior historical 14.9–15.3 FPS remains unchanged.

## Next
Build the renderbench and renderer contract targets. Run:
```sh
python3 tests/render/verify_nereid_ocean_lod.py --self-test
python3 tests/render/verify_nereid_ocean_lod.py "$BUILD_ROOT/aiverse_renderbench" "$OUTPUT_ROOT/ocean-control" 3 --capture-control
```
Inspect all three camera reports, dry/capture/wet timings, actual counters and generated frames. Repeat with the native GLES device host when available; the standalone GLES fragment harness remains separate. Only select a capture or shader optimization after evidence. Full Mac quick and compliance required before squash into main.

Changed paths: engine/render/Renderer3D.h, engine/render/Renderer3D.cpp, apps/renderbench/Bench.h, tests/render/verify_nereid_ocean_lod.py, docs/features/nereid-ocean-acceptance.json, docs/nereid/HANDOFF.md and this handoff. Roadmap remains in-progress.
