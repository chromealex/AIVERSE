# Stage 3D.8.3.9

Commit 90dfab8e40e7b119dbd1a0163df8de1ef814f564 adds planet-filtered resident region overlap invalidation, influence expansion and eight-corner world-to-local AABB conversion into geometry journal. Requires complete resident coverage including ghost samples, valid orthonormal frames, old/new union edit bounds and conservative numeric margins. Linear scan; influence may be applied again downstream, conservatively over-invalidating. Native region registry, PHYSIS gravity, unloaded region revision tracking and GPU integration pending. No builds/tests or main merge.
