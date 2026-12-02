# Stage 3D.8.3.7

Commit c38736398844a4797f768abd7b2f22142c667161 adds normalized cube-face directions, inverse dominant-axis projection with X/Y/Z tie priority, extended UV seam remapping and FP64 radial tangent frames. Frame orientation uses a reference-axis switch near poles; not continuous across that switch. Mapping alone does not guarantee seamless height samples or cross-region invalidation. Native TerraWeave mapping convention must be checked before integration. PHYSIS gravity, region IDs, GPU kernels and tests pending. No main merge.
