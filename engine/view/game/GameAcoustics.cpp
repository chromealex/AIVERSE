// GPU-TWIN: exempt — copies a list of buildings into the sound space when it changes.
#include "GameAcoustics.h"
#include "engine/audio/Audio.h"
#include "engine/game/GameCore.h"
#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <tuple>

namespace aiverse::game {
namespace {
[[noreturn]] void fail(const std::string& path, const std::string& what) { throw std::runtime_error("propagation" + path + ": " + what); }
float number(const Json& j, const std::string& path, double lo, double hi) {
    if (!j.isNumber() || !(j.toDouble() >= lo && j.toDouble() <= hi)) fail(path, "expected a number from " + std::to_string(int(lo)) + " to " + std::to_string(int(hi)));
    return float(j.toDouble());
}
std::string surface(const Json& j, const std::string& path) {
    if (j.isString() && audio::findSoundSurface(j.str()) >= 0) return j.str();
    std::string all;
    for (const auto& s : audio::soundSurfaces()) all += (all.empty() ? "" : ", ") + std::string(s.name);
    fail(path, "expected one of " + all);
}
} // namespace

std::unique_ptr<GameAcoustics> GameAcoustics::make(const Json& bank, const Rules& rules) {
    const Json& j = bank["propagation"];
    if (j.isNull()) return nullptr;
    if (!j.isObject()) fail("", "expected an object");
    auto a = std::make_unique<GameAcoustics>();
    a->kinds_.resize(rules.types.size());
    a->config_ = j;
    for (const auto& [k, v] : j.members()) {
        if (k == "cell") a->cell_ = number(v, ".cell", .25, 8);
        else if (k == "height") a->height_ = number(v, ".height", 1, 100);
        else if (k == "reach") a->reach_ = number(v, ".reach", 1, 1000);
        else if (k == "ground") a->ground_ = surface(v, ".ground");
        else if (k == "structures") {
            const int s = audio::findSoundSurface(surface(v, ".structures"));
            for (size_t t = 0; t < rules.types.size(); ++t) if (rules.types[t].structure) a->kinds_[t].surface = s;
        } else if (k != "types" && k != "maps") fail("." + k, "unknown key");
    }
    if (!j["types"].isNull() && !j["types"].isObject()) fail(".types", "expected an object");
    for (const auto& [name, v] : j["types"].members()) {
        const std::string at = ".types." + name;
        const auto t = std::find_if(rules.types.begin(), rules.types.end(), [&](const auto& x) { return x.id == name; });
        if (t == rules.types.end()) fail(at, "unknown type");
        Kind& kind = a->kinds_[size_t(t - rules.types.begin())];
        if (v.type() == Json::Type::Bool && !v.boolean()) { kind.surface = -1; continue; }       // sound passes: a fence, a field
        if (v.isString()) { kind.surface = audio::findSoundSurface(surface(v, at)); continue; }
        if (!v.isObject()) fail(at, "expected a surface, false or {\"surface\", \"height\"}");
        for (const auto& [k, x] : v.members()) {
            if (k == "surface") kind.surface = audio::findSoundSurface(surface(x, at + ".surface"));
            else if (k == "height") kind.height = number(x, at + ".height", 0, 100);
            else fail(at + "." + k, "unknown key");
        }
    }
    if (!j["maps"].isNull() && !j["maps"].isObject()) fail(".maps", "expected an object");
    for (const auto& [name, v] : j["maps"].members()) {
        for (const auto& [k, x] : v.members()) if (k != "boxes" && k != "openings") fail(".maps." + name + "." + k, "unknown key");
        audio::SoundSpace probe({0, 0, 0}, 1, 1, 1, 1);
        audio::paintSoundSpace(probe, v, "propagation.maps." + name);
    }
    return a;
}

void GameAcoustics::attach(audio::AudioEngine& audio, Simulation& sim, const std::string& map) {
    detach();
    auto* core = sim.module().getIf<GameCore>();
    if (!core) return;
    const MapGrid& grid = core->state(sim).grid;
    audio::SoundSpaceConfig c;
    float cell = cell_;                                       // a large map gets larger cells
    while (double(grid.w) * grid.h * (height_ + cell) / (double(cell) * cell * cell) > 1.5e6) cell *= 1.25f;
    c.cell = cell;
    c.corner = {0, -cell, 0};
    c.size = {std::max(1, int(std::ceil(float(grid.w) / cell))), int(std::ceil(height_ / cell)) + 1, std::max(1, int(std::ceil(float(grid.h) / cell)))};
    c.reach = reach_;
    travel_ = std::make_unique<audio::SoundPropagation>(audio, c);
    map_ = config_["maps"][map];
    walls_ = collect(sim);
    paint();
    travel_->finish();
    wait_ = 0;
}

std::vector<GameAcoustics::Wall> GameAcoustics::collect(Simulation& sim) const {
    std::vector<Wall> out;
    const World& w = sim.world();
    auto* core = sim.module().getIf<GameCore>();
    w.eachExistingConst<Unit>([&](Entity e, const Unit& u) {
        const auto* at = w.tryGetConst<Transform>(e);
        if (!at || u.type >= kinds_.size() || kinds_[u.type].surface < 0 || u.hp <= Real{} || (u.flags & kUnitUnderConstruction)) return;
        const Kind& kind = kinds_[u.type];
        const float base = float(core->levelAt(sim, at->pos)) * float(core->rules().levelHeight.toDouble());
        const auto add = [&](float x, float z, float width, float depth) { out.push_back({x, z, width, depth, base, kind.height, kind.surface}); };
        const auto real = [](Real v) { return float(v.toDouble()); };
        if (const auto& walls = core->rules().types[u.type].walls; !walls.empty())      // the shape that already stops shots
            for (const auto& b : walls) add(real(at->pos.x) + real(b[0]), real(at->pos.z) + real(b[1]), real(b[2]), real(b[3]));
        else if (const auto* f = w.tryGetConst<Footprint>(e))
            add(float(f->x) + float(f->w) / 2, float(f->y) + float(f->h) / 2, float(f->w), float(f->h));
    });
    std::sort(out.begin(), out.end(), [](const Wall& a, const Wall& b) { return std::tie(a.z, a.x, a.width, a.depth, a.surface) < std::tie(b.z, b.x, b.width, b.depth, b.surface); });
    return out;
}
void GameAcoustics::paint() {
    auto& s = travel_->space();
    s.clear();
    const uint8_t ground = uint8_t(audio::findSoundSurface(ground_) + 1);
    for (int z = 0; z < s.size()[2]; ++z) for (int x = 0; x < s.size()[0]; ++x) s.set(x, 0, z, ground);
    for (const auto& w : walls_)
        s.box({w.x, w.base + w.height / 2, w.z}, {w.width, w.height, w.depth}, 0, audio::soundSurfaces()[size_t(w.surface)].name);
    if (!map_.isNull()) audio::paintSoundSpace(s, map_, "propagation.maps");
}
void GameAcoustics::update(Simulation& sim, double dt) {
    if (!travel_) return;
    wait_ -= dt;
    if (wait_ <= 0) {
        wait_ = .2;
        if (auto now = collect(sim); now != walls_) { walls_ = std::move(now); paint(); }
    }
    travel_->update();
}

} // namespace aiverse::game
