# neural-materials

Owner: agents. Branch: `5.2.0`. Tested commit: `4f1377c85`.

**Done.** Maps of one surface compressed together into two feature textures and a network of 616 numbers that the material shader decodes, with a comparison against the source and block compression. A material graph of the existing renderer; features are ordinary textures with mips and streaming. Training is offline.

**Files.** `engine/render/neural/NeuralSurface.h`; document `docs/neural-materials.md`, skill `aiverse-neural-materials`, page `demos/neural-materials`.

**Checked.** Tests `neural_surface*` and the operations over MCP: `docs/evidence/neural-materials-520.json`, `docs/evidence/systems-520-studio.json`. Run on Linux x64 with gcc, the shader on lavapipe Vulkan, the page in Chrome with WebGL 2. The page ran cold, warm and as a phone, frames looked at.

**Not checked.** Metal, phones, Windows, arm64. Memory is 9.6 and 38 times below the source maps, 1.6 and 6.4 below block compression, measured. Frame time on a real GPU is not measured yet.

**Limits.** Fine relief is kept better by BC5; the pixel shader is heavier.

**Next.** Mac check through the coordinator, then the item goes out with 5.2.0.
