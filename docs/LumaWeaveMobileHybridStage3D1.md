# Stage 3D.1

Commit f00e5a74a98689a443a86eca5ce84ae50edc81d5 adds FP64 region-local vector math and unsigned point-to-triangle distance, including segment fallback for degenerate triangles and nonfinite input rejection. Intended CPU reference for Metal/Vulkan mesh-to-SDF generation. No signed classification, BVH, brick generation or GPU implementation yet. Extremely large or ill-conditioned local coordinates require additional numeric bounds. No builds/tests or main merge. Next BVH acceleration and conservative error accounting.
