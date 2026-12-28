// Calls engine/fledge/texture_gen.fdg.
#include "TextureGen.h"
#include "engine/fledge/Call.h"
#include <stdexcept>

namespace nemi::render {
using namespace fledge::detail;

std::vector<std::string> texturePatterns() {
    const ThreadMemory memory;
    const auto all = texts(nemi_fdg_texture_patterns());
    std::vector<std::string> names;
    for (size_t i = 0; i < all.size(); i += 2) names.push_back(all[i]);
    return names;
}

std::string texturePatternHelp() {
    const ThreadMemory memory;
    const auto all = texts(nemi_fdg_texture_patterns());
    std::string out;
    for (size_t i = 0; i + 1 < all.size(); i += 2) out += all[i] + ": " + all[i + 1] + "\n";
    return out;
}

Json texturePatternColors(const std::string& pattern) {
    const ThreadMemory memory;
    const auto made = nemi_fdg_texture_palette(given(pattern));
    if (made.len == 0) throw std::invalid_argument("unknown texture pattern");
    Json out = Json::array();
    for (int64_t i = 0; i < made.len; i += 3) {
        Json rgb = Json::array();
        for (int64_t c = 0; c < 3; ++c) rgb.push(Json::number(double(made.ptr[i + c]), 9));
        out.push(rgb);
    }
    return out;
}

float textureNoise(float u, float v, int period, int octaves, uint32_t seed) { return nemi_fdg_texture_noise(u, v, period, octaves, seed); }
float textureVoronoi(float u, float v, int period, uint32_t seed) { return nemi_fdg_texture_cells(u, v, period, seed); }

void generateTexture(const Json& spec, Image& out) {
    const ThreadMemory memory;
    int32_t size = 0;
    fl_arr_u8 pixels{};
    if (nemi_fdg_texture_make(given(spec.dump(0)), {&size, 1}, &pixels)) throw std::runtime_error(nemi_fdg_error());
    out.width = out.height = size;
    out.rgba.assign(pixels.ptr, pixels.ptr + pixels.len);
    out.name = "generated:" + spec.getStr("pattern", "noise");
}

} // namespace nemi::render
