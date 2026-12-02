# Block C21

3fae4644b93f9254cc86f452236ee8794fcd6b46 adds Metal/Vulkan HDR specular replacement compute with confidence and strength weighting, validated decomposition and fallback to original scene. Requires exact existing indirect specular contribution in same linear exposure; direct specular remains untouched. Native PRISMA binding, texture packing, temporal filtering and actual GPU validation pending. No builds/tests or main merge.
