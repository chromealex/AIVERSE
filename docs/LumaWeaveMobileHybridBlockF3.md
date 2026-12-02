# Block F3

114f4cb5827ad8827b4983b2208a2727239d3254 adds native query compute creation and checked dispatch using existing TextureResourcesRayQuery layout, Metal acceleration slot 1 and Vulkan slot 0. No bindless table requested. Host owns TLAS snapshot, ordering and lifetime. Ray count budget does not bound traversal cost. Alpha handling, evidence fusion and native frame integration pending. Shader compilation and real GPU execution unverified; no tests or main merge.
