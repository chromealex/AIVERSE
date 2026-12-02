# Stage 4.7B

3a1310e2079c3dec0c0360846ed7b12a92e88cfb adds Metal/GLSL per-probe hit/clear/unknown reduction and active/uninitialized classification, 16-byte evidence ABI, checked RHI dispatch and operation budget. One thread per probe loops over its rays. Caller owns initialized evidence buffer, actual capacities and fences. Explicit exclusion, metadata publication, GPU scheduling and native integration remain pending. No builds/tests or main merge.
