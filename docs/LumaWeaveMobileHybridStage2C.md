# Stage 2C — GPU depth reduction

Commit 358969ae0149b9f6cdf70c4cd4068ddd536cb17e adds Metal and Vulkan GLSL source kernels in engine/render/LumaWeaveHybridDepthShaders.h.

Init normalizes reversed Z and writes min/max pairs. Reduce reads valid 2x2 children and writes conservative ranges. Host must allocate explicit ceil-sized RG32F levels, bind equal-sized source/destination for init, dispatch ceil(extent/8) groups for GLSL, and insert write-to-read synchronization between levels. Metal source depth format compatibility must be validated or adapted through an RHI depth copy. Vulkan storage format support must be checked. No native floor-sized mip chain assumption.

No shader compilation, GPU dispatch, RHI integration or tests performed. GLES backend and GPU traversal remain pending. RG32F is a correctness-first format; bandwidth optimization requires conservative quantization and real mobile profiling. Next: GPU traversal and resource scheduling, then parity tests. No main merge.
