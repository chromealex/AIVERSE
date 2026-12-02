# Stage 3D.8.3.12

Commit cbd9f2abc1dd6035286848c018e4c7c29acb0e29 adds Metal/Vulkan compute pipeline factory and checked heightfield interval dispatch using StorageUniforms, two storage slots and 64-thread groups. Validates declared buffer sizes, sample budget, counts, finite parameters and aliasing. Host owns actual buffers, verified height payload and conservative errors, synchronization, resource lifetime. Interval quantization, atlas publication, planetary GPU kernel and native scene integration pending. No compilation/tests or main merge.
