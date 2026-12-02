# Stage 3D.2

Commit d940fdd30c92b8f99f80b09aec977328d25e3251 adds CPU FP64 median-split triangle BVH, eight-triangle leaves, AABB distance pruning, near-first traversal, bounded stack and visit limit. Exhausted queries return unknown rather than unsafe distance. Build budget covers new logical reserved arrays, not peak replacement or allocator overhead. Region-local coordinates bounded to 1e9 meters. Separate reference BVH, not integrated with existing engine BVH or GPU. Next signed classification and brick generation. Metal/Vulkan GPU implementation pending. No builds/tests or main merge.
