# Block C12

Corrected 24 known hybrid headers using StorageUniforms to declare nine descriptor slots (uniform binding 8). This is descriptor span, not number of used storage buffers. Vulkan backend requires eight storage descriptors and one uniform descriptor for this layout. Metal shaders unchanged. Targeted source audit only; repository-wide audit and actual Vulkan pipeline creation still required. Devices with fewer than eight storage descriptors need alternate layout/fallback. No builds/tests or main merge.
