# Fledge in the engine: render

Code: `render`, `gfx`, `fx`, `view`, `ui`, `compute` and what is left of the shaders. Rules: [Fledge in the engine](../fledge-in-engine.md).

| Part | In Fledge | It took the place of |
| --- | --- | --- |
| Textures in blocks (ETC2, EAC, BC1 to BC5, BC7) and their files: KTX2, DDS, BLP with its JPEG | `texture_blocks.fdg`, `texture_files.fdg`, `texture_blp.fdg` | `engine/render/TextureCodec.cpp`, `ImageDds.cpp`, `ImageBlp.cpp` |
| Pictures packed in BC1, BC3, BC4 and BC5, smaller levels, DDS files of them | `texture_pack.fdg` | the code in `engine/render/TextureBcEncode.h` |

## Textures

`engine/render/TextureCodec.h`, `DdsTexture.h` and `TextureBcEncode.h` declare the functions, `engine/fledge/TextureFiles.cpp` and
`TexturePack.cpp` call the Fledge code. A picture is unpacked in one call (`decodePicture`); a call for one block (`decodeBlock`) costs
1 µs, so do not call it for each block of a picture.

Different from the C++ before:

- A KTX2 or DDS file larger than 2 GB is refused.
- All levels of a KTX2 file are checked before the first is unpacked, so a file with several faults may be refused with another message.
- A JPEG in a BLP whose channels do not divide each other (3 to 2) is read in proportion; the C++ read outside its memory. Values beyond
  the range of an integer go to its end.

2048 x 2048 pixels to RGBA, milliseconds before and now (Linux container, x64, GCC, other work on the machine): ETC2 21 / 32, ETC2 with
alpha 25 / 41, EAC 12 / 31, BC1 8 / 25, BC3 12 / 28, BC4 10 / 24, BC5 63 / 38, BC7 130 / 90. These are paths of a graphics card without the
format and of tools: the client gives the blocks to the card.

Noise of 1024 x 1024 pixels packed: BC1 21 / 13, BC3 38 / 39, BC4 22 / 28, BC5 42 / 54; the next smaller level 9 / 17, of colours 47 / 21, of
normals 11 / 16.

`GPU-TWIN: exempt` for reading files: the work is a stream of bits at load time, and a card that has the format takes the blocks as they are.
Packing and smaller levels have their twin in `engine/compute/shaders/block_textures.fdg`. `SIMD: exempt`: the C compiler makes vectors of
the loops where it can; blocks go through tables and bits.
