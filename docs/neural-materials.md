# Neural materials

The colour, normal, roughness, metalness and occlusion maps of one surface repeat the same structure: the joint between two tiles is dark, low, rough and
shaded at once. Ordinary compression packs every map alone. `render::neural` stores them together: two small RGBA8 images of learned features and a network of
616 numbers that turns them back into all eight values inside the material shader.

Code: `engine/render/neural/NeuralSurface.h`. Command line: `aiverse_neural_bake`. Page: `demos/neural-materials`.

## Use

```
neural_material_compress {"material": "floor", "tier": "small"}                 what it would cost and lose; nothing is saved
neural_material_compress {"material": "floor", "tier": "small", "apply": true}  two PNG in content/textures/neural/, block "neural" in the material
neural_material_check {}                                                        which compressed materials have changed originals
neural_material_restore {"material": "floor"}                                   the original maps back
```

In Studio the same tools are in the Models panel.

The block takes the place of `texture`, `normalMap`, `metallicRoughnessMap` and `occlusionMap`; `color` stays a tint and everything else (`uvScale`, `emissive`,
team colour) works as before. `from` remembers the original files: they stay in the project but are no longer loaded by the game.

| Tier | Features | Against RGBA8 with three maps | Against BC1 + BC5 + BC1 |
|---|---|---|---|
| `detail` | 1/2 and 1/4 of the side | 9.6 times smaller | 1.6 times smaller |
| `small` | 1/4 and 1/8 of the side | 38 times smaller | 6.4 times smaller |

## What it costs in quality

Measured on surfaces of the engine's museum, 9000 steps, PSNR in dB against the source (more is closer):

| Surface | | Memory | Colour | Normal | Mean normal error | Roughness |
|---|---|---|---|---|---|---|
| Wood, 1024 x 1024 | detail | 1.67 MB | 45.8 | 37.8 | 1.52° | 41.5 |
|  | small | 0.42 MB | 42.3 | 35.6 | 1.93° | 37 |
|  | blocks | 2.67 MB | 43.5 | 47.9 | 0.28° | 43.8 |
| Tiles, 1024 x 768 | detail | 1.25 MB | 53.7 | 47.8 | 0.33° | 49.4 |
|  | small | 0.31 MB | 50 | 43.8 | 0.52° | 44.7 |
|  | blocks | 2.00 MB | 43.7 | 56.4 | 0.04° | 45.8 |

Colour comes out closer than BC1 in the detail tier. Fine relief does not: BC5 keeps normals better, always. For a surface where grain in moving shine matters, pass
`keepNormalMap` (the normal map stays an ordinary texture) or stay with block compression. `neural_material_compress` prints this comparison for your own material before anything is saved.

## What it costs in time

Three vases of the page on an Apple M3 Ultra (Metal, median GPU frame of three runs):

| | Source maps | Detail | Small |
|---|---|---|---|
| 1280 x 720 | 0.72 ms | 0.83 ms | 0.82-0.83 ms |
| 2560 x 1440 | 3.24-3.27 ms | 3.68-3.74 ms | 3.65-3.72 ms |

That is 13-16 % of the frame for three large objects. The close frame at 1280 x 720 against the source maps: wood 45.6 dB (detail) and 37.6 (small), tiles 48.4 and 44.0.
The small tier draws thin steep seams darker than the source: its features are too coarse for their normals. Take `detail` for such surfaces.

## How it works

- Features are ordinary textures: mips, wrapping, anisotropic filtering and streaming are those of the renderer. The training sees the mips too, so distant surfaces do not shimmer or shift.
- The network is 12 → 16 → 16 → 8. Its input is the eight features and four waves that tell where inside a feature texel the pixel lies; they fade with distance.
- The renderer reads normal maps up to four times wider than other maps once their texels are smaller than a pixel, so that grain does not glitter. The decoder
  does the same: it runs twice in such pixels, for the normal and for the rest, and once close up.
- The weights are constants of the shader, so every neural material is a shader of its own. The feature images and the block are the whole asset; there is no runtime
  to load and no compute pass. It is a material graph (`Material::shaderGraph`) and works on WebGL 2, WebGPU, Metal, Vulkan and GLES.
- Training is Adam on the CPU: SIMD kernels, all cores, the same bytes with any instruction set and any number of threads.

## Limits

- Opaque surfaces only. Emission, team masks and transparency are not part of the block.
- The maps must have one size, sides multiples of 32 up to 4096.
- A material has one graph: `neural` and `shaderGraph` exclude each other, and `aiverseMacro` does not work on a material with a graph.
- A shader per material: right for large unique surfaces, wrong for hundreds of small props.
- The pixel shader runs 36 matrix products, twice where texels are smaller than a pixel. On phones measure the frame before choosing it.
