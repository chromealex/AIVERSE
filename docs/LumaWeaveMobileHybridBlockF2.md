# Block F2

3888bd3907d9b46ef005228c2fff0f0d3043365c adds Metal intersection_query and Vulkan GL_EXT_ray_query shaders with shared 32-byte candidate hit ABI, ray bounds and instance mask. Reuses existing TLAS. Opaque-only candidate semantics; alpha/transmission and coverage certification pending. Pipeline creation and dispatch adapter pending. No builds/tests or main merge.
