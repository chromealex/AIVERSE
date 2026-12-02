# Stage 2E.14

Commit fd672dff3dd6a1aeb4e715e0fa0d7d9a2fc9a3d3 adds HybridViewRuntime. ensure allocates depth levels, compact atlas, RGBA32F hits and RGBA16F resolve under a combined logical per-view budget; matching keys reuse allocations. run invalidates publication before dispatch and publishes only after all four passes encode successfully. retire transfers textures to existing bounded retirement queue; release requires completion or unsubmitted allocations.

Host must create/destroy pipelines, supply compatible input textures and matrices, synchronize passes and final consumers, manage per-view instances, retire on resize and account for pending allocations across views. One mode per run; output is overwritten by next run. Publication means encoded, not completed. No automatic PRISMA/LENS wiring, global budget, GLES, fallback or temporal reconstruction. No builds/tests or main merge. Next: host integration and pipeline lifetime, then multi-effect outputs and fallback.
