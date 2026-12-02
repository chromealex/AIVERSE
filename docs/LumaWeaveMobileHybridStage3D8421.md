# Stage 3D.8.4.21

Commit 8bebfe1ec5b214818b2862f68d05fb901dd1f000 adds shared Metal/Vulkan single-brick ray kernel with signed/unsigned decode, eight-sample interpolation, conservative step, coverage exit and explicit candidate/miss/unknown/budget status. Ray/hit ABI 32 bytes each, params 64 bytes. Host must validate page identity, bounds, finite settings, conservative FP32 error and dispatch budgets. RHI dispatch, multi-brick continuation, refinement, normals and lighting integration pending. No builds/tests or main merge.
