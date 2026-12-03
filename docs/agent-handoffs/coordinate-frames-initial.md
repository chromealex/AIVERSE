# Medical SDK 0.2 — coordinate-frames

2026-12-03 · feature/medical_sdk · synced base 679c9629085cca5932e40bab5071a5aa70d59d7e.
One active area, shared physics math. Follow physical-units-initial.md and docs/medical-sdk-plan.md.
Delivery scope in docs/features/coordinate-frames.json. Reuse FixedLinear, FixedMatrix, PhysicalUnits
and Archive. Calibrate from a common origin and three axis landmarks in world millimetres.
Accept nonuniform spacing and handedness changes. Test round trips, degenerate and out-of-range
inputs, time lookup and transactional restore. No scene writer or new global state.
Tests and CI NOT RUN at registration. Next implement the native API and CTest.
