# Stage 3D.8.3.18

Commit d035494f3e6dccb44cc117b0a190a53bbb3ae938 extends SdfTerrainPipeline with opt-in regional planetary compute handle and compile-time parameter dispatch. Shares interval reduction, quantization, copy, publication and fence lifetime. Planetary mode must be selected at initialization; existing planar owner must be safely shut down before enabling it. Host still owns buffers, tile streaming, ordering, error bounds and publication verification. Native TerraWeave integration, mixed mesh/terrain composition and GPU acceptance pending. No builds/tests or main merge.
