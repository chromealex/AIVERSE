// Calls engine/fledge/subsurface.fdg.
#include "Subsurface.h"
#include "engine/fledge/Call.h"

namespace nemi::render {
using namespace fledge::detail;
namespace {

// A block as Fledge takes it.
struct Flat {
    float numbers[17]{};
    int32_t marks[6]{};
    Flat() = default;
    explicit Flat(const Subsurface& s)
        : numbers{s.color.x, s.color.y, s.color.z, s.mfp.x, s.mfp.y, s.mfp.z, s.strength, s.backlight, s.backlightFalloff, s.wrap,
                  s.thinTransmission, s.transmissionTint.x, s.transmissionTint.y, s.transmissionTint.z, s.thickness, s.anisotropy, s.ior},
          marks{int32_t(s.mode), s.thicknessChannel, s.thicknessTex, s.localLights, s.ambientTransmission, s.occlusionAffectsScatter} {}
    fl_arr_f32 n() { return {numbers, 17}; }
    fl_arr_int m() { return {marks, 6}; }
    Subsurface block(std::string preset) const {
        const float* n = numbers;
        Subsurface s;
        s.mode = SubsurfaceMode(marks[0]);
        s.preset = std::move(preset);
        s.color = {n[0], n[1], n[2]};
        s.mfp = {n[3], n[4], n[5]};
        s.strength = n[6];
        s.backlight = n[7];
        s.backlightFalloff = n[8];
        s.wrap = n[9];
        s.thinTransmission = n[10];
        s.transmissionTint = {n[11], n[12], n[13]};
        s.thickness = n[14];
        s.thicknessTex = marks[2];
        s.thicknessChannel = uint8_t(marks[1]);
        s.anisotropy = n[15];
        s.ior = n[16];
        s.localLights = marks[3];
        s.ambientTransmission = marks[4];
        s.occlusionAffectsScatter = marks[5];
        return s;
    }
};

} // namespace

const std::vector<SubsurfaceParameter>& subsurfaceParameters() {
    static const std::vector<SubsurfaceParameter> all = [] {
        const ThreadMemory memory;
        const auto words = texts(nemi_fdg_subsurface_keys());
        std::vector<SubsurfaceParameter> out;
        for (size_t i = 0; i < words.size() / 3; ++i) {
            const SubsurfaceRange r = nemi_fdg_subsurface_range(int32_t(i));
            out.push_back({words[i * 3], words[i * 3 + 1], r.low, r.high, r.usual, words[i * 3 + 2]});
        }
        return out;
    }();
    return all;
}

const SubsurfaceParameter* subsurfaceParameter(const std::string& key) {
    for (const auto& p : subsurfaceParameters())
        if (key == p.key) return &p;
    return nullptr;
}

const std::string& subsurfacePresetText() {
    static const std::string all = [] {
        const ThreadMemory memory;
        return text(nemi_fdg_subsurface_presets());
    }();
    return all;
}

const Json& subsurfacePresetCatalog() {
    static const Json catalog = Json::parse(subsurfacePresetText());
    return catalog;
}

std::vector<std::string> subsurfacePresetNames() {
    std::vector<std::string> out;
    for (const auto& [name, value] : subsurfacePresetCatalog()["presets"].members()) out.push_back(name);
    return out;
}

bool subsurfacePreset(const std::string& name, Subsurface& s) {
    const ThreadMemory memory;
    Flat flat;
    if (!nemi_fdg_subsurface_preset(given(name), flat.n(), flat.m())) return false;
    s = flat.block(name);
    return true;
}

Subsurface subsurfacePreset(const std::string& name) {
    Subsurface s;
    subsurfacePreset(name, s);
    return s;
}

bool applySubsurfaceJson(Subsurface& s, const Json& o, const SubsurfaceWarning& warn, const SubsurfaceTextureLoader& loadTexture) {
    bool good = true;
    const auto fail = [&](const std::string& message) {
        if (warn) warn("subsurface: " + message);
        good = false;
    };
    std::vector<std::string> said;
    {
        const ThreadMemory memory;
        const std::string document = o.dump(-1);
        Flat flat(s);
        fl_arr_str list{};
        if (nemi_fdg_subsurface_apply(given(document), given(s.preset), flat.n(), flat.m(), &list)) said = {s.preset, "", "", nemi_fdg_error()};
        else said = texts(list), s = flat.block(said[0]);
    }
    for (size_t i = 3; i < said.size(); ++i) fail(said[i]);
    if (said[1].empty()) return good;
    const std::string& path = said[2];
    if (!loadTexture) fail("thicknessMap needs a texture loader here");
    else if (const int picture = loadTexture(path); picture < 0) fail("thicknessMap '" + path + "' could not be loaded");
    else s.thicknessTex = picture;
    return good;
}

Json subsurfaceToJson(const Subsurface& s) {
    const ThreadMemory memory;
    Flat flat(s);
    return Json::parse(text(nemi_fdg_subsurface_text(flat.n(), flat.m(), given(s.preset))));
}

Subsurface subsurfaceFrom(std::string_view bytes) {
    Flat flat;
    constexpr size_t numbers = sizeof flat.numbers, all = numbers + sizeof flat.marks;
    if (bytes.size() < all) return {};
    std::memcpy(flat.numbers, bytes.data(), numbers);
    std::memcpy(flat.marks, bytes.data() + numbers, sizeof flat.marks);
    return flat.block(std::string(bytes.substr(all)));
}

Subsurface legacySubsurface(float thinTransmission, float sssStrength, float3 sssColor, float sssScale, float sssThickness) {
    if (!(thinTransmission > 0) && !(sssStrength > 0)) return {}; // most materials, for every draw
    const ThreadMemory memory;
    Flat flat;
    nemi_fdg_subsurface_from_old(thinTransmission, sssStrength, sssColor.x, sssColor.y, sssColor.z, sssScale, sssThickness, flat.n(), flat.m());
    return flat.block({});
}

SubsurfaceGpuRows gpuPackSubsurface(const Subsurface& s, int thicknessSource) {
    const ThreadMemory memory;
    Flat flat(s);
    SubsurfaceGpuRows rows{};
    nemi_fdg_subsurface_pack(flat.n(), flat.m(), thicknessSource, {&rows.v[0][0], 20});
    return rows;
}

} // namespace nemi::render
