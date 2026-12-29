#include "HeatOps.h"
#include "SoundGenOps.h"
#include "engine/world/heat/HeatEcs.h"
#include <algorithm>
#include <map>

namespace nemi::editor {
namespace {
constexpr uint32_t kRate = 20;
constexpr float kZero = 273.15f;

Json count(uint64_t n) { return Json::number(int64_t(n)); }

Json moment(const World& world, int tick) {
    std::map<std::string, std::array<int, 2>> cells;
    float low = 1e9f, high = -1e9f;
    world.eachExistingConst<heat::HeatVolume>([&](Entity, const heat::HeatVolume& v) {
        const auto& n = v.field.config().size;
        for (int z = 0; z < n[2]; ++z) for (int y = 0; y < n[1]; ++y) for (int x = 0; x < n[0]; ++x) {
            const int m = v.field.at(x, y, z);
            if (!m) continue;
            ++cells[heat::materials()[size_t(m - 1)].name][v.field.liquid(v.field.index(x, y, z))];
            const float t = v.field.kelvin(x, y, z) - kZero;
            low = std::min(low, t); high = std::max(high, t);
        }
    });
    Json r = Json::object(), all = Json::array();
    for (const auto& [name, c] : cells) {
        Json m = Json::object();
        m.set("name", Json::string(name)); m.set("solid", count(uint64_t(c[0]))); m.set("liquid", count(uint64_t(c[1])));
        all.push(std::move(m));
    }
    r.set("matter", std::move(all));
    r.set("coldest", exactNumber(low)); r.set("hottest", exactNumber(high)); r.set("tick", count(uint64_t(tick)));
    return r;
}

Json materials() {
    Json list = Json::array();
    for (const auto& m : heat::materials()) {
        Json o = Json::object();
        o.set("name", Json::string(m.name));
        o.set("melts", exactNumber(m.melts)); o.set("latent", exactNumber(m.latent)); o.set("boils", exactNumber(m.boils));
        o.set("capacity", exactNumber(m.capacity)); o.set("conducts", exactNumber(m.conducts));
        list.push(std::move(o));
    }
    return list;
}

Json check(const Json& section) {
    const auto scene = heat::parseHeat(section, kRate);
    size_t cells = 0;
    for (const auto& v : scene.volumes) cells += v.field.cells();
    Json r = Json::object();
    r.set("volumes", count(scene.volumes.size())); r.set("sources", count(scene.sources.size())); r.set("cells", count(cells));
    return r;
}

Json run(const Json& section, int ticks) {
    auto scene = heat::parseHeat(section, kRate);
    World world;
    for (auto& v : scene.volumes) world.add<heat::HeatVolume>(world.create(), std::move(v));
    for (const auto& s : scene.sources) world.add<heat::HeatSource>(world.create(), s);
    Json moments = Json::array(), r = Json::object();
    moments.push(moment(world, 0));
    uint64_t melted = 0, frozen = 0, boiled = 0;
    for (int i = 1; i <= ticks; ++i) {
        heat::stepHeat(world);
        melted = frozen = boiled = 0;
        world.eachExistingConst<heat::HeatVolume>([&](Entity, const heat::HeatVolume& v) { melted += v.melted; frozen += v.frozen; boiled += v.boiled; });
        if (melted && !r.has("firstMelting")) r.set("firstMelting", count(uint64_t(i)));
        if (frozen && !r.has("firstFreezing")) r.set("firstFreezing", count(uint64_t(i)));
        if (i * 10 / ticks != (i - 1) * 10 / ticks) moments.push(moment(world, i));
    }
    r.set("melted", count(melted)); r.set("frozen", count(frozen)); r.set("boiled", count(boiled));
    r.set("moments", std::move(moments));
    return r;
}
} // namespace

std::optional<Json> heatAnswer(const std::string& what, const Json& with) {
    if (what == "heat.materials") return materials();
    if (what == "heat.check") return check(with);
    if (what == "heat.run") return run(with["heat"], int(with.getInt("ticks")));
    return std::nullopt;
}

} // namespace nemi::editor
