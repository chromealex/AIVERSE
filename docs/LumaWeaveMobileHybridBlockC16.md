# Block C16

aed904593c41933d296f850599d37f25669b43f2 adds Metal/Vulkan fixed two-record per ray VT feedback, explicit ray cone mip selection, clamp page addressing, contribution priority and checked dispatch with nine-slot StorageUniforms layout. Zero priority invalidates unused records. Output 64 bytes per ray. Async readback, deduplication of GPU records and native streamer integration pending. No builds/tests or main merge.
