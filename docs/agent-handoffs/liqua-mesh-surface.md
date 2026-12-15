# LIQUA meshed surface

## F19 · plan · 2026-12-16
Branch claude/project-thread-tf8bqe at 3363bd11d4d14cfdd3bcfbf8a909afca459e58e2.
Implement opt-in anisotropic particle density and a bounded marching cubes
extractor. Compare CPU against Metal, validate Vulkan and GLES shaders.
Reuse render::MeshBuilder for mesh assembly. Keep existing splats until pass
integration is verified. Tests NOT RUN. See feature manifest for paths.
