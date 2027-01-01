// GPU block-compressed textures (CPU side): KTX 2.0 container reader and CPU fallback decoders. The code is Fledge
// (engine/fledge/texture_*.fdg); engine/render/fledge/TextureFiles.cpp calls it.
//
// parseKtx2 extracts the raw block data of every mip level so the RHI can upload it as-is when the
// GPU supports the format (ETC2/EAC on GLES3/WebGL2 mobile, BC on desktop, ASTC on Apple/Android).
// decodeBlocks expands one level to RGBA8 for GPUs that lack the format.
//
// Block layouts follow the Khronos Data Format Specification (ETC1/ETC2/EAC), the D3D/BPTC
// specifications (BC1/BC3/BC4/BC7) and the KTX 2.0 specification for the container.
#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <iterator>
#include <memory>
#include <span>
#include <string>
#include <vector>

namespace nemi::render {

// None = uncompressed RGBA8 (levels hold width*height*4 bytes each).
enum class BlockFormat : uint8_t { None, ETC2_RGB8, ETC2_RGBA8, EAC_R11, BC1, BC3, BC4, BC7, ASTC_4x4, ASTC_6x6, BC5, BC6H_UFloat, BC6H_SFloat };

struct CompressedImage {
    BlockFormat format = BlockFormat::None;
    int width = 0, height = 0;          // of level 0, in pixels
    int depth = 1;                      // 3D depth, mip-shrunk per level
    int arrayLayers = 1;                // KTX2 array elements, excluding faces
    int faces = 1;                      // 1 or 6 (cube/cube-array)
    bool oneDimensional = false;        // KTX2 height=0, represented as 1
    bool threeDimensional = false;      // source declared a volume, even if depth=1
    bool srgb = false;                  // colour data is sRGB-encoded (use the *_SRGB GPU format)
    uint32_t vkFormat = 0;              // original VkFormat from the KTX2 header
    // Every mip retains all array layers, faces and volume slices in file
    // image order. Legacy 2D material fallback uses slice 0.
    std::vector<std::vector<uint8_t>> levels;
};

// Bytes per block (BC1/ETC2_RGB8/EAC_R11/BC4: 8; ETC2_RGBA8/BC3/BC5/BC7/ASTC: 16); 4 for None (per pixel).
inline int blockBytes(BlockFormat f) {
    switch (f) {
    case BlockFormat::None: return 4;
    case BlockFormat::ETC2_RGB8: case BlockFormat::EAC_R11: case BlockFormat::BC1: case BlockFormat::BC4: return 8;
    default: return 16;
    }
}
// Block edge in pixels: 6 for ASTC_6x6, 4 for the other block formats, 1 for None.
inline int blockDim(BlockFormat f) { return f == BlockFormat::None ? 1 : f == BlockFormat::ASTC_6x6 ? 6 : 4; }
// ASTC: no CPU decoder, usable only where the GPU samples it natively.
inline bool isAstc(BlockFormat f) { return f == BlockFormat::ASTC_4x4 || f == BlockFormat::ASTC_6x6; }
inline const char* blockFormatName(BlockFormat f) {
    constexpr const char* names[] = {"RGBA8", "ETC2_RGB8", "ETC2_RGBA8", "EAC_R11", "BC1", "BC3", "BC4", "BC7", "ASTC_4x4", "ASTC_6x6",
                                     "BC5", "BC6H_UFloat", "BC6H_SFloat"};
    return size_t(f) < std::size(names) ? names[size_t(f)] : "?";
}
inline int levelWidth(const CompressedImage& img, int level) { return std::max(1, img.width >> level); }
inline int levelHeight(const CompressedImage& img, int level) { return std::max(1, img.height >> level); }
inline int levelDepth(const CompressedImage& img, int level) { return std::max(1, img.depth >> level); }
inline int levelImageCount(const CompressedImage& img, int level) { return img.arrayLayers * img.faces * levelDepth(img, level); }
// Expected byte size of one level: ceil(w/dim) * ceil(h/dim) * blockBytes, or w*h*4 for None.
inline size_t levelByteSize(BlockFormat f, int width, int height) {
    if (width <= 0 || height <= 0) return 0;
    const int d = blockDim(f);
    return size_t((width + d - 1) / d) * size_t((height + d - 1) / d) * size_t(blockBytes(f));
}

// True when bytes start with the KTX 2.0 identifier.
inline bool isKtx2(const std::string& bytes) { return bytes.compare(0, 12, "\xABKTX 20\xBB\r\n\x1A\n", 12) == 0; }

// KTX2 parser (none or Zstandard supercompression): retain all array layers,
// cube faces and 3D volume slices. BasisLZ/UASTC still need transcoding.
// Malformed payloads fail without out-of-bounds reads.
bool parseKtx2(const std::string& bytes, CompressedImage& out, std::string& err);

// Decodes one level to tightly packed RGBA8 (levelWidth x levelHeight). Supported: None, ETC2_RGB8,
// ETC2_RGBA8, EAC_R11 (-> r,0,0,255), BC1, BC3, BC4 (-> r,0,0,255), BC7. ASTC returns false.
// BC1 three-colour blocks decode index 3 as transparent black, or opaque black when vkFormat is
// BC1_RGB_* (131/132). BC3 colour is always four-colour (S3TC spec).
bool decodeBlocks(const CompressedImage& in, int level, std::vector<uint8_t>& rgba);
// CPU-decode one 2D slice of a mip (array-layer, then face, then volume slice).
bool decodeBlocksSlice(const CompressedImage& in, int level, int imageIndex,
                       std::vector<uint8_t>& rgba);

// The same for blocks in memory; `solid` makes every pixel opaque.
bool decodePicture(BlockFormat f, std::span<const uint8_t> blocks, int width, int height, bool solid, std::vector<uint8_t>& rgba);

// Decodes one 4x4 block of format f (not None / ASTC) into 16 RGBA8 pixels, row-major (64 bytes).
// Returns false for formats without a CPU decoder. A call costs more than a block: use decodePicture for many.
bool decodeBlock(BlockFormat f, const uint8_t* block, uint8_t out[64]);

// The largest level of a file for a material. `blocks`: the mip chain as it is in the file, for BC1, BC3 and BC7 in DDS.
struct FilePicture {
    int width = 0, height = 0;
    std::vector<uint8_t> rgba;
    std::shared_ptr<CompressedImage> blocks;
};
// DirectDraw Surface: BC1 to BC5, BC7 and pixels described by masks; of cubes and arrays the first face. No volumes, floats or
// signed formats.
bool decodeDds(const std::string& bytes, FilePicture& out);
// Blizzard BLP1 (JPEG, palette) and BLP2 (palette, DXT, BGRA).
bool decodeBlp(const std::string& bytes, FilePicture& out);

} // namespace nemi::render
