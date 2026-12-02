# Stage 2E.29

97378544e7c00aab06e0e28e5bb8dbe9bf6b5ed2 fixes signed oct normals and invalid roughness guide rejection in upsample after inspecting SurfaceGBuffer.h. a2bf41ac532f70021c0167767fb58599a8976009 adds backend-independent TraceResolutionGovernor with 1/2/4 divisors, EMA, 20 over-budget and 120 under-budget observations, immediate thermal downgrade and ceil extents. Host must supply actual timing and thermal state; no native wiring yet. Fused composite reconstruction remains pending, as do linear depth weighting and GPU validation. No builds/tests or main merge.

## Follow-up audit
Signed oct normal decoding and invalid surface rejection fixed in 5d03d23f2955c0f841df9f3d9c3d4fc6b68485e5; specular coverage and Metal sampled slot count fixed in c379c94fce363d41e73c8d61a114940b73ac6c0e. Existing fused path and guide wiring inspected. GPU compilation and execution remain unverified. No main merge.
