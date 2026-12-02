# Stage 2E.16

Commit fb71241e90bb6ad6c1fecdf43a3dcaa9ac76144e adds HybridPipelineOwner for Metal and Vulkan. It creates depth, pack, fused trace and resolve pipelines, rolls back failed initialization and gates destruction on the existing graphics-use tracker. Host must mark every submitted use including partial failures and must not destroy before unsubmitted work is submitted or discarded. Explicit shutdown required before device destruction.

Metal and Vulkan are mandatory peer backends. Future features must provide both shader implementations or explicit capability fallback. Acceptance requires real Metal execution on Apple Silicon/iOS, Vulkan SPIR-V compilation, validation and real GPU execution including Android, CPU reference parity and mobile timing/memory measurements. GLES remains capability-dependent fallback. No builds/tests performed. Renderer wiring, global budget and active-mode allocation remain pending. No main merge.
