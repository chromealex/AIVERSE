# Stage 3C.2E

2a8c1202dc1846c92468fb40159b30374af817f7 adds MSL/GLSL queue consumer, count clamp, camera-to-grid rigid transform, per-ray maximum distance, approximate normal and source index output. Uniform ABI 352 bytes, input/output 48 bytes each. Vulkan StorageUniforms slots 0..4 and uniform 8; host must select layout and validate rigid transform, capacities, finite inputs and fences. Normals are grid-local. No RHI dispatch wrapper or actual indirect invocation yet. No builds/tests or main merge.
