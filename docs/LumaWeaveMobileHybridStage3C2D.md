# Stage 3C.2D

43c5a2472c40476b7f98f14312695b9ea0970534 adds Metal/GLSL GPU indirect argument generation, 12-byte indirect buffer and checked RHI dispatch. Uses StorageUniforms Vulkan layout for writable indirect buffer. Counts clamp to capacity; minimum one group requires consumer to guard against zero count. Consumer must use 64x1 groups on both backends; verify Metal indirect threadgroup sizing and GPU barriers. No SDF queue consumer or coordinate transform yet. No builds/tests or main merge.
