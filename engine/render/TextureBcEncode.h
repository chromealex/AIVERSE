// Pictures packed in BC1, BC3, BC4 and BC5 for exported textures, their smaller levels and DDS files of them. The same input
// gives the same bytes. In Fledge: engine/fledge/texture_pack.fdg, called by engine/render/fledge/TexturePack.cpp.
#pragma once
#include "TextureCodec.h"
#include <cstddef>
#include <cstdint>
#include <span>
#include <string>
#include <vector>

namespace nemi::render::bc_encode {
enum class Format { BC1, BC3, BC4, BC5 };
Format parseFormat(const std::string& name); // "bc1"; throws std::invalid_argument
inline int bytes(Format f) { return f == Format::BC1 || f == Format::BC4 ? 8 : 16; }
inline BlockFormat blockFormat(Format f) {
    return f == Format::BC1 ? BlockFormat::BC1 : f == Format::BC3 ? BlockFormat::BC3 : f == Format::BC4 ? BlockFormat::BC4 : BlockFormat::BC5;
}

// One level of any size. encodeLevel is for exports: it throws std::invalid_argument above 1024 pixels a side.
std::vector<uint8_t> packPicture(std::span<const uint8_t> rgba, int w, int h, Format f);
std::vector<uint8_t> encodeLevel(std::span<const uint8_t> rgba, int w, int h, Format f);

// sRGB to light, from 0 to 1.
float linear(float x);

// The next smaller level: colours are added as light and by their alpha, normals get length 1 again.
std::vector<uint8_t> nextMip(std::span<const uint8_t> rgba, int w, int h, bool color, bool normal);

struct Encoded {
    std::string dds;
    size_t payload = 0, rgbaBytes = 0;
    int levels = 0;
};
// `blocks` holds the levels one after another, the largest first. Both throw std::invalid_argument.
Encoded wrapDds(int w, int h, Format f, bool color, int levels, std::span<const uint8_t> blocks);
Encoded encodeDds(std::span<const uint8_t> rgba, int w, int h, Format f, bool color, bool normal, bool mips);
} // namespace nemi::render::bc_encode
