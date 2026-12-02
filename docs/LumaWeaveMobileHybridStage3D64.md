# Stage 3D.6.4

Commits 92441d99767090fbc5936ae0ca7b88ae69290892 and a6729aee6c54e5fca8662dab30d94a3edf8d458e align Vulkan uniform binding with StorageUniforms binding 8. Commit fd11f1f9737f2859f6ca4488df606530647b7b36 adds pipeline creation for reference and BVH shaders and checked BVH dispatch with declared buffer sizes, nonaliasing, sample count, finite uniforms and visit budget checks. Host owns actual buffer allocations, pipeline lifetime, synchronization and numeric error. No reference dispatch helper, async scheduling, quantization or GPU validation yet. No builds/tests or main merge.
