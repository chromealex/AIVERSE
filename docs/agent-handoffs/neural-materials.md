# neural-materials

Owner: agents. Branch: `5.2.0`. Tested commit: `b80c397d6`.

**Done.** Maps of one surface compressed together into two feature textures and a network of 616 numbers that the material shader decodes, with a comparison against the source and block compression. A material graph of the existing renderer; features are ordinary textures with mips and streaming. Training is offline.

**Files.** `engine/render/neural/NeuralSurface.h`; document `docs/neural-materials.md`, skill `aiverse-neural-materials`, page `demos/neural-materials`.

**Checked.** Tests `neural_surface*` and the operations over MCP: `docs/evidence/neural-materials-520-normals.json`, `docs/evidence/neural-materials-520-studio.json`. Run on Linux x64 with gcc, the shader on lavapipe Vulkan, the page in Chrome with WebGL 2. The page ran cold, warm and as a phone, frames looked at.

**After the Mac check.** Seams of the compressed wood were nearly black and its grain glittered. The renderer reads normal maps up to four times wider than other maps
(`normalFilter` in `ModelShaders.h`) and the decoder did not. Now it decodes the normal in a wide pass of its own where texels are smaller than a pixel. Close view on lavapipe
against the source maps: wood 32.4 to 39.3 dB (detail), 30.7 to 34.5 (small); tiles 37.2 to 40.8, 36.8 to 38.7. `neural_surface_vulkan` checks the wide pass; page rebuilt and checked.

**Not checked.** Phones, Windows, arm64. Memory is 9.6 and 38 times below the source maps, 1.6 and 6.4 below block compression, measured. On an Apple M3 Ultra the GPU frame of the page is 13-16 % longer than with the source maps (0.72 to 0.83 ms at 1280x720, 3.26 to 3.73 ms at 2560x1440).

**Limits.** The small tier still draws thin steep seams of the wood darker than the source: its features are too coarse for them. Fine relief is kept better by BC5; the pixel shader is heavier.

**Next.** the item goes out with 5.2.0.
