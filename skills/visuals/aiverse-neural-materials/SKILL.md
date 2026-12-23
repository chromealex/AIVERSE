---
name: aiverse-neural-materials
description: Compress the maps of a material together with a small network that the shader decodes, compare detail and memory with the source and block compression. Use when texture memory of large PBR surfaces is the problem, or the words are neural texture compression, NTC, latent textures.
---

# Neural materials

Reference: `docs/neural-materials.md`. Code: `engine/render/neural/NeuralSurface.h`.

1. Find what is worth it: opaque materials with a colour, a normal and a metallic/roughness map of 1024 or more, one size. Many small props with one material each are not.
2. `neural_material_compress {"material": name, "tier": "small"}` without `apply`. Read `comparison`: `neural.db` against `blocks.db`, map by map, and `normalDegrees`.
3. Colour under 35 dB or normals over 3 degrees: try `detail`, then more `steps`. Still worse than blocks where it matters: leave the material alone and say so.
4. With `apply` the images and the block are written. Look at the surface close, at a flat angle and far away, with the light moving.
5. Compare the frame time on the weakest target device before and after. Memory goes down, the pixel shader gets heavier.
6. After editing the original maps: `neural_material_check` shows `stale`; compress again. `neural_material_restore` takes it back.
7. In C++: `neural::compress`, `neural::decode`, `neural::compare`, `neural::setNeural`. Outside a project: `aiverse_neural_bake`.

Tests: `neural_surface` (bytes equal over instruction sets and threads, quality floors), `neural_material_mcp`, the shader against the decoder in `neural_surface_vulkan`.
