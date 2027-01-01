// The functions of engine/render/TextureCodec.h and DdsTexture.h, in Fledge (texture_blocks.fdg, texture_files.fdg, texture_blp.fdg).
#include "engine/render/DdsTexture.h"
#include "engine/fledge/Call.h"

namespace nemi::render {
using namespace fledge::detail;

namespace {
static_assert(int(BlockFormat::BC1) == Format_Bc1 && int(BlockFormat::ASTC_6x6) == Format_Astc6 && int(BlockFormat::BC6H_SFloat) == Format_Bc6Signed);

fl_arr_u8 bytesOf(const std::string& file) {
    return {reinterpret_cast<uint8_t*>(const_cast<char*>(file.data())), int64_t(file.size())};
}

// Fledge gives what a level holds; this makes room for it.
bool take(const std::string& file, const Texture& t, bool ktx, CompressedImage& out, std::string& err) {
    out.format = BlockFormat(t.format);
    out.width = t.width;
    out.height = t.height;
    out.depth = t.depth;
    out.arrayLayers = t.layers;
    out.faces = t.faces;
    out.oneDimensional = t.line;
    out.threeDimensional = t.volume;
    out.srgb = t.srgb;
    out.vkFormat = uint32_t(t.vulkan);
    out.levels.resize(size_t(t.levels));
    for (int level = 0; level < t.levels; ++level) {
        auto& bytes = out.levels[size_t(level)];
        bytes.resize(size_t(nemi_fdg_texture_level_size(t, level)));
        const auto made = items(std::span(bytes));
        if (ktx ? nemi_fdg_ktx2_level(bytesOf(file), t, level, made) : nemi_fdg_dds_level(bytesOf(file), t, level, made)) {
            err = nemi_fdg_error();
            out = {};
            return false;
        }
    }
    return true;
}

bool open(const std::string& file, bool ktx, CompressedImage& out, std::string& err) {
    out = {};
    err.clear();
    if (file.size() > kMost) {
        err = "the texture is larger than 2 GB";
        return false;
    }
    const ThreadMemory memory;
    Texture t{};
    if (ktx ? nemi_fdg_ktx2_open(bytesOf(file), &t) : nemi_fdg_dds_open(bytesOf(file), &t)) {
        err = nemi_fdg_error();
        return false;
    }
    return take(file, t, ktx, out, err);
}
} // namespace

bool parseKtx2(const std::string& bytes, CompressedImage& out, std::string& err) { return open(bytes, true, out, err); }
bool parseDdsTexture(const std::string& bytes, CompressedImage& out, std::string& err) { return open(bytes, false, out, err); }

bool decodeBlock(BlockFormat f, const uint8_t* block, uint8_t out[64]) {
    if (f == BlockFormat::None) return false;
    const ThreadMemory memory;
    return nemi_fdg_texture_block(Format(f), {const_cast<uint8_t*>(block), blockBytes(f)}, {out, 64});
}

bool decodePicture(BlockFormat f, std::span<const uint8_t> blocks, int width, int height, bool solid, std::vector<uint8_t>& rgba) {
    if (width <= 0 || height <= 0 || f == BlockFormat::None || size_t(width) * size_t(height) * 4 > kMost || blocks.size() > kMost) return false;
    rgba.resize(size_t(width) * size_t(height) * 4);
    const ThreadMemory memory;
    return nemi_fdg_texture_picture(Format(f), items(blocks), width, height, solid, items(std::span(rgba)));
}

bool decodeBlocksSlice(const CompressedImage& in, int level, int imageIndex, std::vector<uint8_t>& rgba) {
    if (level < 0 || size_t(level) >= in.levels.size() || in.width <= 0 || in.height <= 0 || imageIndex < 0 ||
        imageIndex >= levelImageCount(in, level))
        return false;
    const int w = levelWidth(in, level), h = levelHeight(in, level);
    const std::span<const uint8_t> bytes = in.levels[size_t(level)];
    const size_t size = levelByteSize(in.format, w, h), from = size_t(imageIndex) * size;
    if (from > bytes.size() || size > bytes.size() - from) return false;
    const auto one = bytes.subspan(from, size);
    if (in.format == BlockFormat::None) {
        rgba.assign(one.begin(), one.end());
        return true;
    }
    if (isAstc(in.format)) return false;   // `rgba` stays as it is: decodeImage tells by it that only the GPU reads this
    return decodePicture(in.format, one, w, h, in.format == BlockFormat::BC1 && (in.vkFormat == 131 || in.vkFormat == 132), rgba);
}

bool decodeBlocks(const CompressedImage& in, int level, std::vector<uint8_t>& rgba) { return decodeBlocksSlice(in, level, 0, rgba); }

bool decodeDds(const std::string& bytes, FilePicture& out) {
    if (bytes.size() > kMost) return false;
    const ThreadMemory memory;
    Texture t{};
    if (nemi_fdg_dds_picture_open(bytesOf(bytes), &t)) return false;
    out.width = t.width;
    out.height = t.height;
    out.rgba.resize(size_t(t.width) * size_t(t.height) * 4);
    bool same = false;
    if (nemi_fdg_dds_picture(bytesOf(bytes), t, items(std::span(out.rgba)), &same)) return false;
    out.blocks.reset();
    if (t.levels == 0) return true;
    out.blocks = std::make_shared<CompressedImage>();
    out.blocks->format = BlockFormat(t.format);
    out.blocks->width = t.width;
    out.blocks->height = t.height;
    out.blocks->srgb = true;
    out.blocks->vkFormat = same ? uint32_t(t.vulkan) : 131u; // BC1 without alpha: uploadModel takes the pixels
    const uint8_t* at = bytesOf(bytes).ptr + t.start;
    for (int level = 0; level < t.levels; ++level) {
        const size_t size = size_t(nemi_fdg_texture_level_size(t, level));
        out.blocks->levels.emplace_back(at, at + size);
        at += size;
    }
    return true;
}

bool decodeBlp(const std::string& bytes, FilePicture& out) {
    if (bytes.size() > kMost) return false;
    const ThreadMemory memory;
    int32_t size[2]{};
    const auto made = nemi_fdg_blp(bytesOf(bytes), {size, 2});
    if (made.len == 0) return false;
    out.width = size[0];
    out.height = size[1];
    out.rgba = copiedAs<uint8_t>(made);
    return true;
}

} // namespace nemi::render
