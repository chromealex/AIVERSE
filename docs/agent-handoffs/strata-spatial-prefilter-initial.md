# STRATA · SPATIUM prefilter (#545)

Plan, 2026-12-16. Branch feature/aiv545_strata_prefilter starts at
affc2c4b13399ef2a48d1397e686e646b932b2d8. Compare ordinary GPU cluster
selection with the existing SpatialSnapshotGpu path on a fixed scene.
Separate rebuild and reuse, CPU encoding and GPU scope time. Check every
selection against the CPU oracle. Use physical devices only. Keep the
production renderer and its fallback unchanged pending evidence.
No new engine algorithm, draw path, API or persisted data. Tests pending.
