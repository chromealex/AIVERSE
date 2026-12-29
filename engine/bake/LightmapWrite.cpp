// Bake folder writer (agent-lightbake): lightmap.json + PNG pages + probes.bin. Host only.
#include "../data/Json.h"
#include "BakeScene.h"
#include "BakeRows.h"
#include "engine/fledge/JsonOut.h"
#if defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wdeprecated-declarations"   // stb_image_write uses sprintf (deprecated in Apple's SDK)
#pragma GCC diagnostic ignored "-Wunused-function"
#pragma GCC diagnostic ignored "-Wmissing-field-initializers"
#pragma GCC diagnostic ignored "-Wsign-compare"
#endif
#define STB_IMAGE_WRITE_STATIC
#define STB_IMAGE_WRITE_IMPLEMENTATION
#define STBI_WRITE_NO_STDIO
#include "../../third_party/stb_image_write/stb_image_write.h"
#if defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

namespace nemi::bake {
namespace {
std::string png(const std::vector<uint8_t>& rgba, int w, int h) {
    std::string out;
    stbi_write_png_compression_level = 9;
    stbi_write_png_to_func([](void* ctx, void* data, int size) { static_cast<std::string*>(ctx)->append(static_cast<const char*>(data), size_t(size)); },
                           &out, w, h, 4, rgba.data(), w * 4);
    return out;
}
} // namespace

bool saveLightmapData(const std::string& folder, const LightmapData& d, const WriteFn& write, std::string& error) {
    using namespace fledge::detail;
    BakeHead h{};
    h.hash = d.hash;
    h.daylight = d.referenceDaylight;
    h.range = d.rgbmRange;
    h.strength = d.intensity;
    h.red = d.shadowColor.x, h.green = d.shadowColor.y, h.blue = d.shadowColor.z;
    h.mode = int32_t(d.mode);
    h.directional = d.directional;
    std::vector<int32_t> pages;
    for (size_t i = 0; i < d.pages.size(); ++i) {
        const auto& p = d.pages[i];
        auto save = [&](const std::string& path, const std::vector<uint8_t>& rgba) {
            if (write(path, png(rgba, p.width, p.height))) return true;
            error = path + ": write failed";
            return false;
        };
        if (!save(folder + "/lm" + std::to_string(i) + ".png", p.rgbm)) return false;
        if (!p.mask.empty() && !save(folder + "/mask" + std::to_string(i) + ".png", p.mask)) return false;
        pages.insert(pages.end(), {p.width, p.height, int32_t(!p.mask.empty())});
    }
    std::vector<BakeSpot> spots;
    for (const auto& [key, r] : d.regions) {   // std::map: sorted keys, reproducible file
        BakeSpot& s = spots.emplace_back();
        s.key = key;
        s.page = r.page;
        s.scale = r.st[0], s.scale_y = r.st[1], s.shift = r.st[2], s.shift_y = r.st[3];
    }
    const auto& t = d.terrain;
    h.page = t.page;
    h.scale = t.st[0], h.scale_y = t.st[1], h.shift = t.st[2], h.shift_y = t.st[3];
    h.x = t.origin[0], h.z = t.origin[1], h.width = t.extent[0], h.depth = t.extent[1];
    const ThreadMemory memory;
    if (const auto& g = d.probes; !g.empty()) {
        h.probe_x = g.origin.x, h.probe_y = g.origin.y, h.probe_z = g.origin.z;
        h.cell_x = g.cell.x, h.cell_y = g.cell.y, h.cell_z = g.cell.z;
        h.nx = g.nx, h.ny = g.ny, h.nz = g.nz;
        const auto bin = nemi_fdg_bake_halves(items(std::span(g.coeffs)));
        if (!write(folder + "/probes.bin", std::string(reinterpret_cast<const char*>(bin.ptr), size_t(bin.len)))) { error = folder + "/probes.bin: write failed"; return false; }
    }
    Json j = fledge::jsonFrom(nemi_fdg_bake_written(h, items(std::span(pages)), items(std::span(spots))));
    try { j.set("settings", Json::parse(d.settingsJson)); j.set("stats", Json::parse(d.statsJson)); } catch (...) {}
    if (!write(folder + "/lightmap.json", j.dump(2) + "\n")) { error = folder + "/lightmap.json: write failed"; return false; }
    return true;
}

} // namespace nemi::bake
