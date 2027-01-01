// The functions of engine/render/TextureBcEncode.h, in Fledge (texture_pack.fdg).
#include "engine/render/TextureBcEncode.h"
#include "engine/fledge/Call.h"
#include <algorithm>
#include <stdexcept>

namespace nemi::render::bc_encode {
using namespace fledge::detail;

namespace {
::Format given(Format f) { return ::Format(blockFormat(f)); }

Encoded taken(const fl_arr_u8& file, int w, int h) {
    constexpr size_t head = 148; // of a DDS file with the head of DirectX 10
    Encoded out;
    out.dds.assign(reinterpret_cast<const char*>(file.ptr), size_t(file.len));
    out.payload = out.dds.size() - head;
    out.levels = uint8_t(out.dds[28]);
    for (int i = 0; i < out.levels; ++i) out.rgbaBytes += size_t(std::max(1, w >> i)) * size_t(std::max(1, h >> i)) * 4;
    return out;
}
} // namespace

Format parseFormat(const std::string& name) {
    for (const Format f : {Format::BC1, Format::BC3, Format::BC4, Format::BC5}) {
        std::string known = blockFormatName(blockFormat(f));
        std::transform(known.begin(), known.end(), known.begin(), [](char c) { return c >= 'A' && c <= 'Z' ? char(c + 32) : c; });
        if (name == known) return f;
    }
    throw std::invalid_argument("Unsupported BC texture export format");
}

std::vector<uint8_t> packPicture(std::span<const uint8_t> rgba, int w, int h, Format f) {
    if (w < 1 || h < 1 || rgba.size() > kMost) throw std::invalid_argument("Invalid BC source extent");
    std::vector<uint8_t> out(levelByteSize(blockFormat(f), w, h));
    const ThreadMemory memory;
    if (!nemi_fdg_texture_pack_level(items(rgba), w, h, given(f), items(std::span(out)))) throw std::invalid_argument("Invalid BC source extent");
    return out;
}

std::vector<uint8_t> encodeLevel(std::span<const uint8_t> rgba, int w, int h, Format f) {
    if (w > 1024 || h > 1024) throw std::invalid_argument("Invalid BC source extent");
    return packPicture(rgba, w, h, f);
}

float linear(float x) { return nemi_fdg_texture_light(x); }

std::vector<uint8_t> nextMip(std::span<const uint8_t> rgba, int w, int h, bool color, bool normal) {
    if (w < 1 || h < 1 || rgba.size() > kMost) throw std::invalid_argument("Invalid BC source extent");
    std::vector<uint8_t> out(size_t(std::max(1, w / 2)) * size_t(std::max(1, h / 2)) * 4);
    const ThreadMemory memory;
    if (!nemi_fdg_texture_half(items(rgba), w, h, color, normal, items(std::span(out)))) throw std::invalid_argument("Invalid BC source extent");
    return out;
}

Encoded wrapDds(int w, int h, Format f, bool color, int levels, std::span<const uint8_t> blocks) {
    if (blocks.size() > kMost) throw std::invalid_argument("Invalid DDS block level");
    const ThreadMemory memory;
    fl_arr_u8 file{};
    if (nemi_fdg_texture_wrap(w, h, given(f), color, levels, items(blocks), &file)) throw std::invalid_argument(nemi_fdg_error());
    return taken(file, w, h);
}

Encoded encodeDds(std::span<const uint8_t> rgba, int w, int h, Format f, bool color, bool normal, bool mips) {
    if (rgba.size() > kMost) throw std::invalid_argument("Invalid BC source image");
    const ThreadMemory memory;
    fl_arr_u8 file{};
    if (nemi_fdg_texture_pack(items(rgba), w, h, given(f), color, normal, mips, &file)) throw std::invalid_argument(nemi_fdg_error());
    return taken(file, w, h);
}
} // namespace nemi::render::bc_encode
