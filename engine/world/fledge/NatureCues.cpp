// engine/world/PhysisNatureCues.h and PhysisTornadoCues.h in Fledge: nature_cues.fdg, nature_looks.fdg.
#include "engine/fledge/Call.h"
#include "engine/world/PhysisTornadoCues.h"
#include <cmath>

namespace nemi::world {
using namespace fledge::detail;
namespace {
enum { kKept = 3 }; // KEPT in nature_cues.fdg

int most(std::uint32_t n) { return int(std::min(n, 0x7fffffffu)); }
FieldGrid grid(const NaturePresentationFrame& f) {
    return {.size = f.cellSize, .x0 = f.originX, .z0 = f.originZ, .wide = f.valid ? f.width : 0, .long_ = f.valid ? f.height : 0};
}

template <class Out> Out effect(const Cue& c) {
    Out out;
    out.op = decltype(out.op)(c.what);
    out.layer = decltype(out.layer)(c.layer);
    out.key = c.key;
    out.x = c.x, out.y = c.y, out.z = c.z, out.scale = c.scale;
    out.tint[0] = c.r, out.tint[1] = c.g, out.tint[2] = c.b, out.tint[3] = c.a;
    return out;
}
template <class Out> Out sound(const Cue& c) {
    Out out;
    out.op = decltype(out.op)(c.what);
    out.sound = decltype(out.sound)(c.layer);
    out.key = c.key;
    out.x = c.x, out.y = c.y, out.z = c.z, out.volume = c.scale, out.pitch = c.r;
    if constexpr (requires { out.positional; }) out.positional = c.g != 0;
    return out;
}

// The commands first, then what runs from now on.
template <class Out> std::vector<Out> split(const fl_arr_Cue& all, std::vector<NatureCue>& kept, Out (*made)(const Cue&)) {
    int64_t n = 0;
    while (n < all.len && all.ptr[n].what != kKept) ++n;
    std::vector<Out> out;
    out.reserve(size_t(n));
    for (int64_t i = 0; i < n; ++i) out.push_back(made(all.ptr[i]));
    static_assert(sizeof(NatureCue) == sizeof(Cue) && offsetof(NatureCue, scale) == offsetof(Cue, scale));
    const auto* first = reinterpret_cast<const NatureCue*>(all.ptr);
    kept.assign(first + n, first + all.len);
    return out;
}
std::size_t count(const std::vector<NatureCue>& cues, int layer) {
    return std::size_t(std::count_if(cues.begin(), cues.end(), [&](const NatureCue& c) { return c.layer == layer; }));
}
std::vector<Whirl> whirls(const NaturePresentationFrame& f) {
    std::vector<Whirl> out;
    out.reserve(f.tornadoes.size());
    for (const auto& t : f.tornadoes)
        out.push_back({.key = t.key, .x = t.x, .y = t.y, .z = t.z, .core = t.coreRadius, .outer = t.outerRadius, .high = t.height, .strength = t.intensity,
                       .wind = t.tangentialWind, .updraft = t.updraft, .move_x = t.moveX, .move_z = t.moveZ, .fire = t.fireness, .spray = t.spray,
                       .soil = t.soil, .backward = t.clockwise, .waterspout = t.waterspout, .over_water = t.overWater});
    return out;
}
int addSounds(Json& bank, std::initializer_list<const char*> names) {
    if (!bank.isObject()) bank = Json::object();
    Json& sounds = bank.member("sounds");
    int added = 0;
    for (const std::string name : names) {
        if (sounds.has(name)) continue;
        const ThreadMemory memory;
        sounds.set(name, Json::parse(text(nemi_fdg_nature_sound(given(std::string_view(name).substr(7)))))); // without "physis_"
        ++added;
    }
    return added;
}
std::string look(const char* name) {
    const ThreadMemory memory;
    return text(nemi_fdg_nature_effect(given(name)));
}
} // namespace

std::size_t NatureFxPlanner::active(NatureFxLayer layer) const { return count(cues_, int(layer)); }
std::vector<NatureFxCommand> NatureFxPlanner::clear() {
    const ThreadMemory memory;
    const auto old = std::move(cues_);
    return split(nemi_fdg_cues_stop(items(std::span(old))), cues_, effect<NatureFxCommand>);
}
std::vector<NatureFxCommand> NatureFxPlanner::plan(const NaturePresentationFrame& f) {
    if (!f.valid) return clear();
    const SmallMemory memory;
    return split(nemi_fdg_cues_fires(items(std::span(f.flames)), f.flameSpacing,
                                     {.flames = most(policy_.maxFlames), .smokes = most(policy_.maxSmoke), .levels = most(policy_.levels),
                                      .flame_least = policy_.flameMinScale, .flame_most = policy_.flameMaxScale, .smoke_least = policy_.smokeMinScale,
                                      .smoke_most = policy_.smokeMaxScale, .every = policy_.smokeEvery},
                                     items(std::span(cues_))),
                 cues_, effect<NatureFxCommand>);
}

std::size_t NatureAudioPlanner::fireVoices() const { return count(cues_, int(NatureSound::FireLoop)); }
bool NatureAudioPlanner::windVoice() const { return !cues_.empty() && cues_.back().layer == int(NatureSound::WindLoop) && cues_.back().level == 1; }
std::vector<NatureAudioCommand> NatureAudioPlanner::clear() {
    const ThreadMemory memory;
    const auto old = std::move(cues_);
    return split(nemi_fdg_cues_silence(items(std::span(old))), cues_, sound<NatureAudioCommand>);
}
std::vector<NatureAudioCommand> NatureAudioPlanner::plan(const NaturePresentationFrame& f, float lx, float ly, float lz, float dt) {
    if (!f.valid) return clear();
    const auto here = f.sample(lx, lz);
    const float x = here.valid ? here.windX : f.meanWindX, z = here.valid ? here.windZ : f.meanWindZ;
    const SmallMemory memory;
    return split(nemi_fdg_cues_fire_sounds(items(std::span(f.clusters)), lx, ly, lz, dt, std::sqrt(x * x + z * z),
                                           {.voices = most(policy_.maxFireVoices), .far = policy_.fireAudibleMeters, .keep = policy_.hysteresis,
                                            .calm = policy_.windMinSpeed, .storm = policy_.windFullSpeed, .slew = policy_.volumeSlewPerSecond},
                                           items(std::span(cues_))),
                 cues_, sound<NatureAudioCommand>);
}

std::size_t TornadoFxPlanner::active(TornadoFxLayer layer) const { return count(cues_, int(layer)); }
std::vector<TornadoFxCommand> TornadoFxPlanner::clear() {
    const ThreadMemory memory;
    const auto old = std::move(cues_);
    return split(nemi_fdg_cues_stop(items(std::span(old))), cues_, effect<TornadoFxCommand>);
}
std::vector<TornadoFxCommand> TornadoFxPlanner::plan(const NaturePresentationFrame& f, float since, double secondsPerTick) {
    if (!f.valid) return clear();
    const auto all = whirls(f);
    std::vector<Thrown> debris, embers;
    debris.reserve(f.debris.size()), embers.reserve(f.embers.size());
    for (const auto& d : f.debris) debris.push_back({.key = d.key, .x = d.x, .y = d.y, .z = d.z, .vx = d.vx, .vy = d.vy, .vz = d.vz, .size = d.size, .flying = d.airborne});
    for (const auto& e : f.embers) embers.push_back({.key = e.key, .x = e.x, .y = e.y, .z = e.z, .vx = e.vx, .vy = e.vy, .vz = e.vz, .size = 1, .flying = 1});
    const WhirlRules rules{.funnels = most(policy_.maxFunnels), .debris = most(policy_.maxDebris), .embers = most(policy_.maxEmbers), .scars = most(policy_.maxScars),
                           .levels = most(policy_.levels), .fire_levels = most(policy_.fireLevels), .spray_levels = most(policy_.sprayLevels),
                           .least_fire = policy_.minFireness, .least_spray = policy_.minSpray, .least_scar = policy_.minScarDepth,
                           .scale = policy_.funnelScalePerCoreMeter, .smallest = policy_.minFunnelScale, .largest = policy_.maxFunnelScale};
    const SmallMemory memory;
    return split(nemi_fdg_cues_whirls(items(std::span(all)), items(std::span(debris)), items(std::span(embers)), items(std::span(f.scour)), grid(f),
                                      items(std::span(f.cells)), since, secondsPerTick, rules, items(std::span(cues_))),
                 cues_, effect<TornadoFxCommand>);
}

std::size_t TornadoAudioPlanner::fireVoices() const { return count(cues_, int(TornadoSound::FireRoar)); }
float TornadoAudioPlanner::fireVolume(std::uint64_t key) const {
    for (const auto& c : cues_)
        if (c.layer == int(TornadoSound::FireRoar) && c.key == key) return c.scale;
    return 0;
}
std::vector<TornadoAudioCommand> TornadoAudioPlanner::clear() {
    const ThreadMemory memory;
    const auto old = std::move(cues_);
    return split(nemi_fdg_cues_silence(items(std::span(old))), cues_, sound<TornadoAudioCommand>);
}
std::vector<TornadoAudioCommand> TornadoAudioPlanner::plan(const NaturePresentationFrame& f, float lx, float ly, float lz, float dt) {
    if (!f.valid) return clear();
    const auto all = whirls(f);
    const SmallMemory memory;
    return split(nemi_fdg_cues_whirl_sounds(items(std::span(all)), lx, ly, lz, dt, most(policy_.maxVoices), policy_.audibleMeters,
                                            policy_.volumeSlewPerSecond, items(std::span(cues_))),
                 cues_, sound<TornadoAudioCommand>);
}

std::string physisFlameEffectJson() { return look("flame"); }
std::string physisSmokeEffectJson() { return look("smoke"); }
std::string physisTornadoEffectJson() { return look("tornado"); }
std::string physisTornadoDebrisEffectJson() { return look("tornado_debris"); }
std::string physisTornadoFireEffectJson() { return look("tornado_fire"); }
std::string physisTornadoSprayEffectJson() { return look("tornado_spray"); }
std::string physisTornadoEmberEffectJson() { return look("tornado_ember"); }
std::string physisTornadoScarEffectJson() { return look("tornado_scar"); }
int addPhysisNatureSounds(Json& bank) { return addSounds(bank, {"physis_fire_loop", "physis_wind_loop"}); }
int addPhysisTornadoSounds(Json& bank) { return addSounds(bank, {"physis_firestorm_loop", "physis_tornado_loop"}); }
} // namespace nemi::world
