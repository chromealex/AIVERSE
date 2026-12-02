# Stage 3D.6.6

Commit 25f1ffff118213ede7577806b755d93b219fd4bd adds bounded host-side GPU job accounting, per-frame work budget, logical memory reservation, duplicate brick suppression, generation tokens, revision checks, fence polling and zero-fence quarantine. Host owns actual buffers and submission, must validate GPU sample results before publication, and release buffers before retire. afterGpuIdle requires externally proven idle. No automatic dispatch orchestration, parallel reduction, GPU page publication or buffer reuse yet. No builds/tests or main merge.
