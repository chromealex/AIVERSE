// Soft ground and soft bodies (engine/world/ground, docs/soft-ground.md) for agents and Studio: the map section "ground", checked by the parser
// of the engine, undoable, and a headless run that tells how deep a load sinks and what it leaves.
#include "Workspace.h"
#include "engine/world/ground/GroundEcs.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <stdexcept>

namespace aiverse::editor {
namespace {
const char* kSection = R"("description":"{fields: [{at: [x, y, z] of the lowest corner, size: [x, z] in metres, is: snow, powder, mud, sand, soil, clay or ash, depth (0.4), cell (0.1), heaps: [{at: [x, z], radius, height}], bodies: [{is: jelly, rubber, foam, flesh, dough or clay, at, size, cells}]}], loads: {unit type: {kind: feet, wheels, tracks, belly or none, mass in kg, width, length, gauge, stride, radius}}}")";
Json number(double v, int digits) { return Json::number(v, digits); }

// Field `index` of the section given or of the open map.
ground::GroundScene scene(Workspace& ws, const Json& p) {
    const Json section = p.has("ground") ? p["ground"] : ws.map.data.extra["ground"];
    if (section.isNull()) throw std::runtime_error("the open map has no \"ground\"; pass one here or set it with ground_set");
    return ground::parseGround(section);
}
} // namespace

void registerGroundOps(Workspace& ws) {
    ws.registerOp({"ground_materials", "Soft grounds and soft bodies for the map section 'ground', and how deep a person of 80 kg, a car and a tank sink into each ground.",
        Json::parse(R"({"type":"object","properties":{},"additionalProperties":false})"),
        [](const Json&) {
            Json list = Json::array(), bodies = Json::array();
            for (const auto& m : ground::materials()) {
                const auto sink = [&](ground::GroundTool t) {
                    ground::GroundField f({.size = {120, 120}, .cell = .05f, .material = m.name, .depth = 3});
                    t.at = {3, 3};
                    return number(double(f.press(t).sink), 3);
                };
                Json o = Json::object();
                o.set("name", Json::string(m.name));
                o.set("carriesPa", number(double(m.soft), 0)); o.set("morePaPerMetre", number(double(m.stiff), 0));
                o.set("aside", number(double(m.aside), 2)); o.set("slope", number(double(m.slope), 2));
                o.set("sinkPerson", sink({.shape = ground::GroundTool::Foot, .width = .1f, .length = .28f, .load = 785}));
                o.set("sinkCar", sink({.shape = ground::GroundTool::Wheel, .width = .22f, .radius = .35f, .load = 3700}));
                o.set("sinkTank", sink({.shape = ground::GroundTool::Box, .width = .5f, .length = 4, .load = 147000}));
                list.push(std::move(o));
            }
            for (const auto& m : ground::softMaterials()) {
                Json o = Json::object();
                o.set("name", Json::string(m.name)); o.set("density", number(double(m.density), 0)); o.set("keepsDents", Json::fromBool(m.yield > 0));
                bodies.push(std::move(o));
            }
            Json r = Json::object();
            r.set("grounds", std::move(list)); r.set("bodies", std::move(bodies));
            return r;
        }});
    ws.registerOp({"ground_preview",
        "Try the map section 'ground' (or the one given here) without a game: a walker with the load of a unit type, or the load given, goes along "
        "'path' over one field. Tells how deep it sinks, how high the rim is and what is left after the slopes have settled. Saves nothing.",
        Json::parse(std::string(R"({"type":"object","properties":{"ground":{"type":"object",)") + kSection + R"j(},"field":{"type":"integer","minimum":0},"type":{"type":"string","description":"a unit type of 'loads'; default: a person of 80 kg"},"path":{"type":"array","description":"[[x, z], ...] metres from the corner of the field; default: across the middle"},"times":{"type":"integer","minimum":1,"maximum":20},"seconds":{"type":"number","minimum":0,"maximum":60,"description":"to settle after the walk (5)"}},"additionalProperties":false})j"),
        [&ws](const Json& p) {
            auto s = scene(ws, p);
            const auto index = size_t(p["field"].isNumber() ? p["field"].toDouble() : 0);
            if (index >= s.fields.size()) throw std::runtime_error("ground_preview: the section has " + std::to_string(s.fields.size()) + " fields");
            ground::GroundLoad load;
            if (const std::string type = p.getStr("type"); !type.empty()) {
                const auto it = s.loads.find(type);
                if (it == s.loads.end()) throw std::runtime_error("ground_preview: 'loads' has no type '" + type + "'");
                load = it->second;
            }
            const auto c = s.fields[index].volume.field.config();
            const double w = double(c.size[0]) * double(c.cell), d = double(c.size[1]) * double(c.cell);
            std::vector<std::array<double, 2>> path;
            for (const Json& q : p["path"].items()) {
                if (!q.isArray() || q.size() != 2 || !q[0].isNumber() || !q[1].isNumber()) throw std::runtime_error("ground_preview: path: expected [[x, z], ...]");
                path.push_back({q[0].toDouble(), q[1].toDouble()});
            }
            if (path.size() < 2) path = {{w * .05, d / 2}, {w * .95, d / 2}};
            World world;
            const Entity field = world.create(), walker = world.create();
            const Vec3 origin = s.fields[index].volume.origin;
            const auto before = s.fields[index].volume.field;
            world.add<ground::GroundVolume>(field, std::move(s.fields[index].volume));
            for (auto& b : s.fields[index].bodies) world.add<ground::GroundBody>(world.create(), ground::GroundBody{std::move(b), field});
            Transform at; at.pos = origin;
            world.add<Transform>(walker, at);
            world.add<ground::GroundWalker>(walker, ground::GroundWalker{.load = load});
            constexpr int kRate = 20;
            double deepest = 0;
            int ticks = 0;
            const auto go = [&](double x, double z) {
                auto& t = world.get<Transform>(walker);
                t.pos.x = origin.x + Json::number(x, 4).fx(); t.pos.z = origin.z + Json::number(z, 4).fx();
                ground::stepGround(world, kRate);
                deepest = std::max(deepest, double(world.get<ground::GroundWalker>(walker).sink));
                if (++ticks > 40000) throw std::runtime_error("ground_preview: the path is too long");
            };
            const int times = int(p["times"].isNumber() ? p["times"].toDouble() : 1);
            for (int k = 0; k < times; ++k) {
                world.get<ground::GroundWalker>(walker).known = false;
                go(path[0][0], path[0][1]);
                for (size_t i = 1; i < path.size(); ++i) {
                    const double dx = path[i][0] - path[i - 1][0], dz = path[i][1] - path[i - 1][1];
                    const int n = std::max(1, int(std::ceil(std::sqrt(dx * dx + dz * dz) / .1)));      // 2 m/s
                    for (int q = 1; q <= n; ++q) go(path[i - 1][0] + dx * q / n, path[i - 1][1] + dz * q / n);
                }
            }
            const uint32_t prints = world.get<ground::GroundWalker>(walker).prints;
            world.get<ground::GroundWalker>(walker).load.kind = ground::GroundLoad::None;
            const double seconds = p["seconds"].isNumber() ? p["seconds"].toDouble() : 5;
            for (int i = 0; i < int(seconds * kRate); ++i) ground::stepGround(world, kRate);
            const auto& after = world.get<ground::GroundVolume>(field).field;
            double track = 0, rim = 0;
            int changed = 0;
            for (int z = 0; z < c.size[1]; ++z) for (int x = 0; x < c.size[0]; ++x) {
                const double moved = double(after.at(x, z) - before.at(x, z)) / ground::kMetre;
                track = std::max(track, -moved); rim = std::max(rim, moved);
                changed += std::abs(moved) > .001;
            }
            Json r = Json::object();
            r.set("prints", Json::number(int64_t(prints))); r.set("deepest", number(deepest, 3)); r.set("trackLeft", number(track, 3)); r.set("rim", number(rim, 3));
            r.set("changedSquareMetres", number(changed * double(c.cell) * double(c.cell), 2));
            char line[200];
            std::snprintf(line, sizeof line, "%u prints in %s: %.0f cm deep, %.0f cm left after %.0f s, a rim of %.0f cm", prints, c.material.c_str(), deepest * 100, track * 100, seconds, rim * 100);
            r.set("summary", Json::string(line));
            return r;
        }});
    ws.registerOp({"ground_set",
        "Set or remove the section 'ground' of the open map: fields of snow, mud, sand and other soft matter that keep the tracks of units, soft "
        "bodies on them, and how each unit type presses the ground. Checked by the engine first, undoable. Omit 'ground' to remove it.",
        Json::parse(std::string(R"({"type":"object","properties":{"ground":{"type":"object",)") + kSection + R"(}},"additionalProperties":false})"),
        [&ws](const Json& p) {
            size_t fields = 0, bodies = 0;
            if (p.has("ground")) {
                const auto s = ground::parseGround(p["ground"]);
                for (const auto& [type, load] : s.loads) if (ws.project.rules.findType(type) < 0) throw std::runtime_error("ground.loads: unknown type '" + type + "'");
                fields = s.fields.size();
                for (const auto& f : s.fields) bodies += f.bodies.size();
            }
            ws.map.beginEdit();
            if (p.has("ground")) ws.map.data.extra.set("ground", p["ground"]); else ws.map.data.extra.erase("ground");
            ws.map.touched();
            Json r = Json::object();
            r.set("ok", Json::fromBool(true));
            r.set("summary", Json::string(p.has("ground") ? "map ground: " + std::to_string(fields) + " fields, " + std::to_string(bodies) + " soft bodies" : "map ground removed"));
            return r;
        }});
}

} // namespace aiverse::editor
