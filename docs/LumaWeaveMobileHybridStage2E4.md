# Stage 2E.4

Implementation 4b9a923d28055bdf2d0154d181f4985d28b91117 adds LumaWeaveHybridDepthPass.h: Metal adapter matching TextureResources bindings, pipeline creation for Metal/Vulkan, and sequential dispatch over allocated levels. Caller owns pipeline and resources. Source must be readable float depth, matching extent; native depth texture adaptation may be required.

No automatic retirement, atlas packing, renderer integration or GPU visibility verification yet. Failed dispatch leaves partial pyramid; caller must not publish it. Verify backend enum, dispatch dimensions, shader compilation, storage format support and inter-encoder barriers on real devices. No builds/tests run. Next: retirement and atlas packing, then trace dispatch. No main merge.
