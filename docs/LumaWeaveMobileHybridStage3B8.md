# Stage 3B.8

c537e5681bcab43fe2248579a4a07c74afd2b907 adds standalone MSL and GLSL batch entrypoints, 32-byte ray/hit records and 304-byte uniform block. Vulkan mixed layout buffers 12..15, uniform 16; Metal buffers 0..3, uniform 8. Kernel writes trace and approximate normal per ray. Host must validate capacities, finite inputs, page versions and dispatch semantics. No RHI dispatch wrapper or actual shader compilation yet. No builds/tests or main merge. Next: checked dispatch and residency publication.
