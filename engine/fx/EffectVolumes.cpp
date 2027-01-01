// Volumes of effects over volume_records.fdg, field_presets.fdg and effect_branches.fdg: gas, fields of fire and smoke, and particles that
// are little clouds. Fledge reads and writes the structs of engine/fx in place, as rows of words.
#include "engine/fledge/Call.h"
#include "engine/fledge/generated/nemi_fdg.h"
#include "engine/fx/SpectraVolumeGraph.h"
#include <array>
#include <cstddef>
#include <mutex>
#include <sstream>

namespace nemi::spectra {
namespace {

using namespace fledge::detail;

// The tables of volume_records.fdg, by their number there.
enum class Record { Field, Gas, GasBox, GasLook, Lamp, Source, Coupling, Cloud, Definition, Light, Mixing };

struct Words {
    fl_arr_f32 f;
    fl_arr_u32 w;
};

Words words(const void* first, size_t bytes) {
    void* at = const_cast<void*>(first);
    return {{static_cast<float*>(at), int64_t(bytes / 4)}, {static_cast<uint32_t*>(at), int64_t(bytes / 4)}};
}

template<class T> Words words(const T& row) {
    static_assert(std::is_trivially_copyable_v<T> && sizeof(T) % 4 == 0 && alignof(T) == 4);
    return words(&row, sizeof(T));
}

bool valid(Record kind, const Words& row) {
    static std::array<std::array<std::vector<int32_t>, 3>, 11> all;
    static std::once_flag once;
    std::call_once(once, [] {
        const SmallMemory memory;
        for (size_t i = 0; i < all.size(); ++i)
            for (size_t k = 0; k < 3; ++k) {
                const fl_arr_int limits = nemi_fdg_volume_limits(int32_t(i), int32_t(k));
                all[i][k].assign(limits.ptr, limits.ptr + limits.len);
            }
    });
    const auto& limits = all[size_t(kind)];
    const auto at = [](const std::vector<int32_t>& list) { return fl_arr_int{const_cast<int32_t*>(list.data()), int64_t(list.size())}; };
    return nemi_fdg_volume_valid(int32_t(kind), at(limits[0]), at(limits[1]), at(limits[2]), {reinterpret_cast<int32_t*>(row.w.ptr), row.w.len}, row.f,
                                 row.w);
}

// The words of a VolumetricParticleMaterial.
Words cloudWords(const VolumetricParticleMaterial& m) {
    constexpr size_t from = offsetof(VolumetricParticleMaterial, density);
    constexpr size_t to = offsetof(VolumetricParticleMaterial, sparseTexture) + 4;
    static_assert(to - from == 22 * 4);
    return words(reinterpret_cast<const char*>(&m) + from, to - from);
}

struct GasRow {
    volume::Config simulation;
    volume::Material material;
    uint32_t light_count = 0;
    std::array<volume::AuthoredLight, 4> lights{};
    uint32_t has_impulse = 0;
    volume::Source impulse;
    float impulse_seconds = 1;
    uint32_t source_count = 0;
    std::array<volume::Source, volume::kMaxSources> sources{};
    float wind = 0, gravity = 0;
};

volume::Asset assetOf(const GasRow& row, const std::string& place, const std::string& wall) {
    volume::Asset a;
    a.simulation = row.simulation;
    a.material = row.material;
    a.lights.assign(row.lights.begin(), row.lights.begin() + row.light_count);
    a.sources.assign(row.sources.begin(), row.sources.begin() + row.source_count);
    if (row.has_impulse) a.impulse = row.impulse;
    a.impulseSeconds = row.impulse_seconds;
    a.obstacle = wall;
    a.physisWindResponse = row.wind;
    a.physisGravityBlend = row.gravity;
    a.attachment = place;
    return a;
}

GasRow rowOf(const volume::Asset& a) {
    GasRow row;
    row.simulation = a.simulation;
    row.material = a.material;
    row.light_count = uint32_t(std::min(a.lights.size(), row.lights.size()));
    std::copy_n(a.lights.begin(), row.light_count, row.lights.begin());
    row.source_count = uint32_t(std::min(a.sources.size(), row.sources.size()));
    std::copy_n(a.sources.begin(), row.source_count, row.sources.begin());
    row.has_impulse = a.impulse.has_value();
    if (a.impulse) row.impulse = *a.impulse;
    row.impulse_seconds = a.impulseSeconds;
    row.wind = a.physisWindResponse;
    row.gravity = a.physisGravityBlend;
    return row;
}

void addLines(std::vector<std::string>& errors, const std::string& text) {
    std::istringstream lines(text);
    for (std::string line; std::getline(lines, line);) errors.push_back(line);
}

} // namespace

bool VolumetricParticleMaterial::valid() const {
    return spectra::valid(Record::Cloud, cloudWords(*this)) && (!texture || (enabled && texture->valid()));
}

bool validParticleVolumeTexturePath(const std::string& path) { return nemi_fdg_volume_path(given(path), given(".spvt")); }

namespace volume {

bool Config::valid() const { return spectra::valid(Record::GasBox, words(*this)); }
bool Source::valid() const { return spectra::valid(Record::Source, words(*this)); }
bool Material::valid() const { return spectra::valid(Record::GasLook, words(*this)); }
bool AuthoredLight::valid() const { return spectra::valid(Record::Lamp, words(*this)); }
bool ParticleVolumeCoupling::valid() const { return spectra::valid(Record::Coupling, words(*this)); }

bool readAsset(const Json& root, Asset& output, std::string& error) {
    const SmallMemory memory;
    GasRow row;
    const std::string json = root.dump(-1);
    const Words to = words(row);
    error = text(nemi_fdg_volume_read(false, given(json), to.f, to.w));
    if (!error.empty()) return false;
    output = assetOf(row, root.getStr("attachment", "world"), root.getStr("obstacle"));
    return true;
}

Json writeAsset(const Asset& a) {
    const SmallMemory memory;
    const GasRow row = rowOf(a);
    const Words from = words(row);
    return Json::parse(text(nemi_fdg_gas_write(from.f, from.w, given(a.attachment), given(a.obstacle))));
}

Asset placedAsset(const Asset& a, float3 by, float scale, bool withBox) {
    const SmallMemory memory;
    GasRow row = rowOf(a);
    const Words to = words(row);
    nemi_fdg_gas_put(to.f, to.w, by.x, by.y, by.z, scale, withBox);
    return assetOf(row, a.attachment, a.obstacle);
}

bool readRay(const Json& ray, std::array<float, 7>& out) {
    const SmallMemory memory;
    const std::string json = ray.dump(-1);
    return nemi_fdg_volume_ray(given(json), {out.data(), 7});
}

bool hasBranches(const Json& graph) {
    for (const auto& n : graph["nodes"].items()) {
        const std::string kind = n.getStr("type");
        if (kind.starts_with("Volume") || kind == "FunctionalVolumeOutput") return true;
    }
    return false;
}

bool compilePresentationGraph(const Json& graph, const Json& overrides, PresentationGraph& output, std::vector<std::string>& errors,
                              const fx::SdfResourceReader& reader) {
    errors.clear();
    const auto fail = [&](const std::string& why) {
        errors.push_back(why);
        return false;
    };
    PresentationGraph next;
    GasRow gas;
    std::string answer;
    {
        const SmallMemory memory;
        const std::string json = graph.dump(-1), values = overrides.dump(-1);
        const Words field = words(next.functionalAsset), box = words(gas), cloud = cloudWords(next.particleMaterial);
        answer = text(nemi_fdg_effect_branches(given(json), given(values), field.f, field.w, box.f, box.w, words(next.coupling).f, cloud.f, cloud.w));
    }
    if (!answer.starts_with('{')) {
        addLines(errors, answer);
        return false;
    }
    const Json parts = Json::parse(answer);
    next.functionalVolume = parts.getBool("field");
    next.volume = parts.getBool("gas");
    next.particleMaterial.enabled = parts.getBool("cloud");
    std::string error;
    if (next.volume) {
        next.volumeAsset = assetOf(gas, parts.getStr("place"), parts.getStr("wall"));
        fx::StaticSdfVolume sdf;
        if (!next.volumeAsset.obstacle.empty() && (!reader || !fx::loadSdfBinary(next.volumeAsset.obstacle, reader, sdf, error)))
            return fail("volume graph: obstacle: " + error);
    }
    if (const std::string path = parts.getStr("texture"); !path.empty()) {
        auto texture = std::make_shared<ParticleVolumeTexture>();
        std::string bytes;
        if (!reader || !reader(path, bytes) || !decodeParticleVolumeTexture(bytes, *texture, error))
            return fail("volumetric particle output: cannot load SPVT: " + path);
        next.particleMaterial.texture = std::move(texture);
    }
    if (const std::string effect = parts.getStr("effect"); !effect.empty()) {
        if (!fx::parseEffectText(effect, "vfx graph", next.particleEffect, errors, reader)) return false;
        next.particles = true;
        next.particleGraph = parts["particles"];
    }
    output = std::move(next);
    return true;
}

} // namespace volume

namespace functional {

bool Definition::valid() const { return spectra::valid(Record::Definition, words(*this)); }
bool Lighting::valid() const { return spectra::valid(Record::Light, words(*this)); }
bool HybridSettings::valid() const { return spectra::valid(Record::Mixing, words(*this)); }
bool SceneFunctionalAsset::valid() const { return spectra::valid(Record::Field, words(*this)); }

bool readFunctionalAsset(const Json& root, SceneFunctionalAsset& out, std::string& error) {
    const SmallMemory memory;
    SceneFunctionalAsset next;
    const std::string json = root.dump(-1);
    const Words to = words(next);
    error = text(nemi_fdg_volume_read(true, given(json), to.f, to.w));
    if (error.empty()) out = next;
    return error.empty();
}

bool writeFunctionalAsset(const SceneFunctionalAsset& asset, Json& out, std::string& error) {
    if (!asset.valid()) {
        error = "Invalid functional asset";
        return false;
    }
    const SmallMemory memory;
    const Words from = words(asset);
    out = Json::parse(text(nemi_fdg_field_write(from.f, from.w)));
    error.clear();
    return true;
}

bool makeFunctionalPreset(const std::string& name, SceneFunctionalAsset& out) {
    const SmallMemory memory;
    SceneFunctionalAsset next;
    const Words to = words(next);
    if (!nemi_fdg_field_preset(given(name), to.f, to.w)) return false;
    out = next;
    return true;
}

} // namespace functional
} // namespace nemi::spectra

namespace nemi::fx {

bool validSdfResourcePath(std::string_view path) { return nemi_fdg_volume_path(fledge::detail::given(path), fledge::detail::given(".sdfbin")); }

} // namespace nemi::fx
