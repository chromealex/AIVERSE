# Block C11

7c57549889da1f3222b46ed1bbf1e9777f6adfe9 adds explicit mip 2D texture sampling via existing TextureResources layout (Vulkan sampled binding 4, storage 12/13, uniform 16; Metal texture 0, buffers 0/1/8). Host batches by texture, certifies residency, generation and sampler parity. Arrays, VT and material evaluation pending. Audit of branch VkCompute.cpp also revealed StorageUniforms requires storageUniformSlots >=9 (uniform at 8); earlier hybrid dispatches using smaller counts need correction before Vulkan acceptance. No builds/tests or main merge.
