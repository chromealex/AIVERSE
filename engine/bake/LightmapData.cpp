// Files of baked light. What stands in them is read and written by engine/fledge/bake_files.fdg; pictures and files are here.
#include "LightmapData.h"
#include "../render/Model.h"
#include "BakeRows.h"
#include "Half.h"
#include "engine/core/HashPrimitives.h"
#include "engine/fledge/RulesDoc.h"
#include <algorithm>

namespace nemi::bake {
using namespace fledge::detail;

float LightmapData::daylight(float3 sky, float3 ground, float3 sun, float elevation) {
    return nemi_fdg_bake_daylight(value(sky), value(ground), value(sun), elevation);
}
float LightmapData::daylightScale(float current) const {
    if (!(referenceDaylight > 1e-5f) || mode == BakedMode::Subtractive) return 1.f;
    return std::clamp(current/referenceDaylight,0.f,8.f);
}

const char* bakedModeName(BakedMode m) {
    return m == BakedMode::Indirect ? "indirect" : m == BakedMode::Subtractive ? "subtractive" : "shadowmask";
}
bool parseBakedMode(const std::string& s, BakedMode& out) {
    const int32_t mode = nemi_fdg_bake_mode_of(given(s));
    if (mode >= 0) out = BakedMode(mode);
    return mode >= 0;
}

uint16_t floatToHalf(float f) { return uint16_t(nemi_fdg_bake_half(f)); }
float halfToFloat(uint16_t h) { return nemi_fdg_bake_from_half(h); }

// FNV-1a with this file's historical basis (one digit short of the standard offset): baked keys stay stable.
uint64_t fnv1a(const void* data, size_t n, uint64_t h) { return fnv1a64(static_cast<const uint8_t*>(data), n, h); }

uint64_t lightmapRegionKey(const std::string& modelPath, int node, const mat4& world) {
    return nemi_fdg_bake_region_key(given(modelPath), node, items(std::span(world.m)));
}

std::string hex64(uint64_t v) {
    const ThreadMemory memory;
    return text(nemi_fdg_bake_hex(v));
}
bool parseHex64(const std::string& s, uint64_t& v) { return nemi_fdg_bake_from_hex(given(s), items(std::span(&v, 1))); }

void encodeRgbm(float3 c, float range, uint8_t out[4]) {
    const ThreadMemory memory;
    std::memcpy(out, nemi_fdg_bake_rgbm(value(c), range).ptr, 4);
}
float3 decodeRgbm(const uint8_t in[4], float range) {
    const float m = float(in[3]) / 255.0f * range / 255.0f;
    return {float(in[0]) * m, float(in[1]) * m, float(in[2]) * m};
}

float3 LightProbeGrid::irradiance(float3 pos, float3 n) const {
    if (empty() || nx <= 0 || ny <= 0 || nz <= 0) return {};
    const struct { float3 origin, cell; int32_t n[3]; } grid{origin, cell, {nx, ny, nz}};
    const ThreadMemory memory;
    const auto c = nemi_fdg_bake_from_probes(value(grid), items(std::span(coeffs)), value(pos), value(n));
    return {c.x, c.y, c.z};
}

std::string bakeFolderFor(const std::string& mapPath) {
    const ThreadMemory memory;
    return text(nemi_fdg_bake_folder(given(mapPath)));
}

namespace {
bool open(const std::string& folder, const ReadFn& read, std::string& error, Json& j) {
    std::string text;
    if (!read(folder + "/lightmap.json", text)) { error = folder + "/lightmap.json: not found"; return false; }
    try { j = Json::parse(text); } catch (const std::exception& e) { error = folder + "/lightmap.json: " + e.what(); return false; }
    return true;
}

void take(const BakeHead& h, LightmapData& out) {
    out.version = 1;
    out.hash = h.hash;
    out.referenceDaylight = h.daylight;
    out.directional = h.directional != 0;
    out.mode = BakedMode(h.mode);
    out.rgbmRange = h.range;
    out.intensity = h.strength;
    out.shadowColor = {h.red, h.green, h.blue};
    out.terrain = {h.page, {h.scale, h.scale_y, h.shift, h.shift_y}, {h.x, h.z}, {h.width, h.depth}};
    out.probes = {{h.probe_x, h.probe_y, h.probe_z}, {h.cell_x, h.cell_y, h.cell_z}, h.nx, h.ny, h.nz, {}};
}

struct Reader {
    const std::string& folder;
    const ReadFn& read;
    LightmapData& out;
    std::string& error;

    bool picture(int page, int width, int height, const std::string& name, bool mask) {
        if (!mask) out.pages.push_back({width, height, {}, {}});
        const std::string path = folder + "/" + name;
        std::string bytes;
        render::Image img;
        if (!read(path, bytes)) { error = path + ": not found"; return false; }
        if (!render::decodeImage(bytes, img) || img.width != width || img.height != height) {
            error = path + ": not a " + std::to_string(width) + "x" + std::to_string(height) + " image";
            return false;
        }
        (mask ? out.pages[size_t(page)].mask : out.pages[size_t(page)].rgbm) = std::move(img.rgba);
        return true;
    }
    bool probes(const std::string& name, uint64_t count) {
        std::string bytes;
        if (count == 0 || count > (1u << 20) || !read(folder + "/" + name, bytes) || bytes.size() != count * 24) {
            error = folder + "/probes.bin: missing or not " + std::to_string(count) + " probes";
            return false;
        }
        out.probes.coeffs.resize(count * 12);
        nemi_fdg_bake_wholes(items(std::span(reinterpret_cast<const uint8_t*>(bytes.data()), bytes.size())), items(std::span(out.probes.coeffs)));
        return true;
    }
};
} // namespace

bool readLightmapHeader(const std::string& folder, const ReadFn& read, LightmapData& out, std::string& error, Json* index) {
    Json own;
    Json& j = index ? *index : own;
    if (!open(folder, read, error, j)) return false;
    out = LightmapData{};
    const ThreadMemory memory;
    const fledge::RulesDoc doc(j);
    BakeHead head{};
    fl_str wrong{};
    fledge::RulesDoc::done(nemi_fdg_bake_header(doc.texts(), doc.spots(), given(folder + "/lightmap.json"), items(std::span(&head, 1)), &wrong));
    if (wrong.len) { error = text(wrong); return false; }
    take(head, out);
    out.settingsJson = j["settings"].dump(-1);
    out.statsJson = j["stats"].dump(-1);
    return true;
}

bool loadLightmapData(const std::string& folder, const ReadFn& read, LightmapData& out, std::string& error) {
    Json j;
    if (!open(folder, read, error, j)) return false;
    out = LightmapData{};
    Reader reader{folder, read, out, error};
    const ThreadMemory memory;
    const fledge::RulesDoc doc(j);
    BakeHead head{};
    fl_str wrong{};
    fledge::RulesDoc::done(nemi_fdg_bake_read(doc.texts(), doc.spots(), given(folder + "/lightmap.json"), items(std::span(&head, 1)),
        {[](void* to, BakeSpot s) { static_cast<LightmapData*>(to)->regions[s.key] = region(s); }, &out},
        {[](void* to, int32_t page, int32_t width, int32_t height, fl_str name, bool mask) { return static_cast<Reader*>(to)->picture(page, width, height, text(name), mask); }, &reader},
        {[](void* to, fl_str name, int64_t count) { return static_cast<Reader*>(to)->probes(text(name), uint64_t(count)); }, &reader}, &wrong));
    auto coeffs = std::move(out.probes.coeffs);
    take(head, out);
    out.probes.coeffs = std::move(coeffs);
    if (const std::string why = text(wrong); !why.empty()) {
        if (why != "?") error = why;
        return false;
    }
    out.settingsJson = j["settings"].dump(-1);
    out.statsJson = j["stats"].dump(-1);
    return true;
}

} // namespace nemi::bake
