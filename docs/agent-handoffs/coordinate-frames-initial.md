# Medical SDK 0.2 — coordinate-frames

2026-12-03 · feature/medical_sdk · synced base 679c9629085cca5932e40bab5071a5aa70d59d7e.
One active area, shared physics math. Follow physical-units-initial.md and https://github.com/chromealex/AIVERSE-SDK-Medical/blob/main/docs/medical-sdk-plan.md.
Delivery scope in docs/features/coordinate-frames.json. Reuse FixedLinear, FixedMatrix, PhysicalUnits
and Archive. Calibrate from a common origin and three axis landmarks in world millimetres.
Accept nonuniform spacing and handedness changes. Test round trips, degenerate and out-of-range
inputs, time lookup and transactional restore. No scene writer or new global state.
Tests and CI NOT RUN at registration. Next implement the native API and CTest.

## 2026-12-03 · native frame calibration

Branch feature/medical_sdk, registration fdc6a5e3548573d918d4f960a523559911eca5bd.
Implementation and clean tested SHA da5bca07743f2e14b3327b563bd818e434a63a2f.
engine/core/CoordinateFrames.h adds frames::Frame and History, using PhysicalUnits, FixedMatrix,
FixedLinear and Archive. Tests in tests/coordinate_frames_test.cpp registered by CMakeLists.txt.
Usage and numeric limits in skills/core/aiverse-math/SKILL.md. Updated https://github.com/chromealex/AIVERSE-SDK-Medical/blob/main/docs/medical-sdk-plan.md,
docs/devlog/systems.json, docs/agents/feature-policy.json and .gitattributes for LF evidence.
Both docs/features/{coordinate-frames,physical-units}.json use the fresh combined report.

A host supplies the shared world ID, owns one history per frame and persists version 1
landmarks and ticks. No changes to existing saves, ECS transforms or Replay. This calibration
takes the world positions of four specific local basis landmarks, not arbitrary point clouds.
Q16 error grows with distance. Validate independent checkpoints across the use domain.
History holds 4096 entries, rejects out-of-order, invalid or cross-world updates, and restores
transactionally. No integrity checksum inside the payload. An enclosing store handles integrity.

AppleClang 17 macOS arm64, B=$BUILD_VOLUME/AIVERSE-builds/medical-sdk,
TMPDIR=$B/tmp/, CLANG_MODULE_CACHE_PATH=$B/modules. Reused 0.1 Debug tree with
`cmake -S . -B "$B/debug"`. Exact build, test and UBSan argv in docs/evidence/coordinate-frames-mac.json.
Output docs/evidence/coordinate-frames-mac.log.txt. Both targets built. Unified runner
`./run-tests.sh --no-build --build-dir "$B/debug" --filter "^(physical_units|coordinate_frames)$"`
PASS 2/2. Summary $B/debug/test-reports/20261203-122800-36378/summary.txt.
Optimized NDEBUG UBSan PASS both. Worst component error on the 289 oblique samples was
5 raw Q16 steps with a limit of 32. Full capacity, every truncation of a two-record archive,
invalid second record and exact restoration passed. Skills and libraries catalogs and skill
routing tests PASS. CI, other platforms and merged-tree Mac quick NOT RUN. No visual changes.
3.2.0 candidate for the first visible measurement demo. Next 0.3: audit time-series owners,
then register unit-tagged channels, independent clocks, missing samples and replay tests.
