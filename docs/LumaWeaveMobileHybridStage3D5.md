# Stage 3D.5 / 3D.6

Commit 6516515d61515031e547c6b51579b78532a0110a adds shared FP32 unsigned triangle distance shader math, Metal and Vulkan source adapters, 48-byte triangle and 32-byte uniform ABI, per-sample parallel generation and evaluation budget helper. Exhaustive triangle scan is a reference path, not production mobile acceleration. Host must validate counts, buffers, finite local coordinates and numerical error. No RHI dispatch, GPU BVH, quantization or asynchronous scheduling yet. No builds/tests or main merge. Next GPU BVH export and bounded traversal, then dispatch integration.
