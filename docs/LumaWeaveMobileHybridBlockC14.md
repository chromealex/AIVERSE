# Block C14

41e17d8362b061699fcdc8cfd9610dd5fea7e71c reuses canonical gfx VirtualTextureSampling GLSL/MSL indexed page-table trilinear helpers with ray-cone explicit virtual LOD, mixed TextureResources RHI and bounded dispatch. Clamp addressing and zero physical gradients selected; host certifies atlas/table snapshot, extents and residency lifetime. Zero fallback is not a validity certificate. Feedback, explicit validity, material evaluation and native integration pending. No builds/tests or main merge.
