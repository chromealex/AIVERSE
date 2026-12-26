// Matter that melts and freezes (engine/world/heat, docs/heat.md) for agents and Studio: the map section "heat", checked by the parser of
// the engine, undoable, and a headless run that says when what melts.
#include "Workspace.h"
#include "engine/world/heat/HeatEcs.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <map>
#include <stdexcept>

namespace aiverse::editor {
namespace {
constexpr uint32_t kRate = 20;
constexpr float kZero = 273.15f;
const char* kSection = R"("description":"{volumes: [{at, size: [x, y, z] in metres, cell (0.25), ambient (20), speed (60 times nature), climate: follow the weather, walls: solid matter and deep liquid stop walkers, drains: liquid runs out over the sides (a melting wall needs it, a pond does not), ground: the ground takes heat, airExchange (12 W/m2K), matter: [{is: material or water or air, at, size: metres from the corner of the volume, temperature}]}], sources: [{at, radius (1), temperature (900), wind (6), enabled}]}, degrees Celsius")";

Json state(const World& world) {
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
    Json r = Json::object(), all = Json::object();
    for (const auto& [name, c] : cells) {
        Json m = Json::object();
        m.set("solid", Json::number(int64_t(c[0]))); m.set("liquid", Json::number(int64_t(c[1])));
        all.set(name, std::move(m));
    }
    r.set("matter", std::move(all));
    if (!cells.empty()) { r.set("coldest", Json::number(double(low), 1)); r.set("hottest", Json::number(double(high), 1)); }
    return r;
}
} // namespace

void registerHeatOps(Workspace& ws) {
    ws.registerOp({"heat_materials", "Materials of the map section 'heat': melting and boiling point in degrees Celsius, latent heat, capacity, conductivity.",
        Json::parse(R"({"type":"object","properties":{},"additionalProperties":false})"),
        [](const Json&) {
            Json list = Json::array();
            for (const auto& m : heat::materials()) {
                Json o = Json::object();
                o.set("name", Json::string(m.name));
                if (m.melts > 0) { o.set("melts", Json::number(double(m.melts - 273), 0)); o.set("latentMJm3", Json::number(double(m.latent), 0)); }
                if (m.boils > 0) o.set("boils", Json::number(double(m.boils - 273), 0));
                o.set("capacityMJm3K", Json::number(double(m.capacity), 2));
                o.set("conductsWmK", Json::number(double(m.conducts), 2));
                list.push(std::move(o));
            }
            Json r = Json::object();
            r.set("materials", std::move(list));
            return r;
        }});
    ws.registerOp({"heat_preview",
        "Run the map section 'heat' (or the one given here) without a game for some seconds and tell what melts, freezes and boils away: "
        "state at the start, at ten moments and at the end, and the second of the first melting and freezing. Saves nothing.",
        Json::parse(std::string(R"({"type":"object","properties":{"heat":{"type":"object",)") + kSection + R"(},"seconds":{"type":"number","minimum":0.1,"maximum":600}},"additionalProperties":false})"),
        [&ws](const Json& p) {
            const Json section = p.has("heat") ? p["heat"] : ws.map.data.extra["heat"];
            if (section.isNull()) throw std::runtime_error("the open map has no \"heat\"; pass one here or set it with heat_set");
            auto scene = heat::parseHeat(section, kRate);
            size_t cells = 0;
            for (const auto& v : scene.volumes) cells += v.field.cells();
            const double seconds = std::clamp(p["seconds"].isNumber() ? p["seconds"].toDouble() : 30, .1, 600.);
            const int ticks = std::max(1, int(std::lround(seconds * kRate)));
            if (double(cells) * ticks > 2e9) throw std::runtime_error("heat_preview: too much work, use fewer seconds or larger cells");
            World world;
            for (auto& v : scene.volumes) world.add<heat::HeatVolume>(world.create(), std::move(v));
            for (const auto& s : scene.sources) world.add<heat::HeatSource>(world.create(), s);
            Json moments = Json::array();
            uint64_t melted = 0, frozen = 0, boiled = 0;
            double firstMelt = -1, firstFreeze = -1;
            const auto moment = [&](int tick) { Json m = state(world); m.set("second", Json::number(double(tick) / kRate, 2)); moments.push(std::move(m)); };
            moment(0);
            for (int i = 1; i <= ticks; ++i) {
                heat::stepHeat(world);
                melted = frozen = boiled = 0;
                static_cast<const World&>(world).eachExistingConst<heat::HeatVolume>([&](Entity, const heat::HeatVolume& v) { melted += v.melted; frozen += v.frozen; boiled += v.boiled; });
                if (melted && firstMelt < 0) firstMelt = double(i) / kRate;
                if (frozen && firstFreeze < 0) firstFreeze = double(i) / kRate;
                if (i * 10 / ticks != (i - 1) * 10 / ticks) moment(i);
            }
            Json r = Json::object();
            r.set("cells", Json::number(int64_t(cells)));
            r.set("melted", Json::number(int64_t(melted))); r.set("frozen", Json::number(int64_t(frozen))); r.set("boiled", Json::number(int64_t(boiled)));
            if (firstMelt >= 0) r.set("firstMelting", Json::number(firstMelt, 2));
            if (firstFreeze >= 0) r.set("firstFreezing", Json::number(firstFreeze, 2));
            r.set("moments", std::move(moments));
            char line[160];
            std::snprintf(line, sizeof line, "%.0f s of the game: %llu cells melted, %llu froze, %llu boiled away", seconds, (unsigned long long)melted, (unsigned long long)frozen, (unsigned long long)boiled);
            r.set("summary", Json::string(line));
            return r;
        }});
    ws.registerOp({"heat_set",
        "Set or remove the section 'heat' of the open map: volumes of ice, wax, metal, lava and other matter that conduct heat, melt, run down, "
        "freeze and boil, and sources that warm or cool them. With 'walls' a wall of ice blocks the way until it melts and a frozen pond "
        "carries. Checked by the engine first, undoable. Omit 'heat' to remove it.",
        Json::parse(std::string(R"({"type":"object","properties":{"heat":{"type":"object",)") + kSection + R"(}},"additionalProperties":false})"),
        [&ws](const Json& p) {
            size_t volumes = 0, sources = 0;
            if (p.has("heat")) { const auto scene = heat::parseHeat(p["heat"], kRate); volumes = scene.volumes.size(); sources = scene.sources.size(); }
            ws.map.beginEdit();
            if (p.has("heat")) ws.map.data.extra.set("heat", p["heat"]); else ws.map.data.extra.erase("heat");
            ws.map.touched();
            Json r = Json::object();
            r.set("ok", Json::fromBool(true));
            r.set("summary", Json::string(p.has("heat") ? "map heat: " + std::to_string(volumes) + " volumes, " + std::to_string(sources) + " sources" : "map heat removed"));
            return r;
        }});
}

} // namespace aiverse::editor
