#include "GroundOps.h"
#include "SoundGenOps.h"
#include "Workspace.h"
#include "engine/world/ground/GroundEcs.h"
#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace nemi::editor {
namespace {
constexpr int kRate = 20;

Json count(uint64_t n) { return Json::number(int64_t(n)); }

Json materials() {
    Json list = Json::array(), bodies = Json::array();
    for (const auto& m : ground::materials()) {
        const auto sink = [&](ground::GroundTool t) {
            ground::GroundField f({.size = {120, 120}, .cell = .05f, .material = m.name, .depth = 3});
            t.at = {3, 3};
            return exactNumber(double(f.press(t).sink));
        };
        Json o = Json::object();
        o.set("name", Json::string(m.name));
        o.set("carriesPa", exactNumber(m.soft)); o.set("morePaPerMetre", exactNumber(m.stiff));
        o.set("aside", exactNumber(m.aside)); o.set("slope", exactNumber(m.slope));
        o.set("sinkPerson", sink({.shape = ground::GroundTool::Foot, .width = .1f, .length = .28f, .load = 785}));
        o.set("sinkCar", sink({.shape = ground::GroundTool::Wheel, .width = .22f, .radius = .35f, .load = 3700}));
        o.set("sinkTank", sink({.shape = ground::GroundTool::Box, .width = .5f, .length = 4, .load = 147000}));
        list.push(std::move(o));
    }
    for (const auto& m : ground::softMaterials()) {
        Json o = Json::object();
        o.set("name", Json::string(m.name)); o.set("density", exactNumber(m.density)); o.set("keepsDents", Json::fromBool(m.yield > 0));
        bodies.push(std::move(o));
    }
    Json r = Json::object();
    r.set("grounds", std::move(list)); r.set("bodies", std::move(bodies));
    return r;
}

// What is asked of one field: the scene, its place in it, and who walks.
struct Asked {
    ground::GroundScene scene;
    size_t index;
    ground::GroundLoad load;
    ground::GroundScene::Field& plot() { return scene.fields[index]; }
};
Asked asked(const Json& with) {
    Asked a{ground::parseGround(with["ground"]), size_t(with["field"].toDouble()), {}};
    if (a.index >= a.scene.fields.size()) throw std::runtime_error("ground_preview: the section has " + std::to_string(a.scene.fields.size()) + " fields");
    if (const std::string type = with.getStr("type"); !type.empty()) {
        const auto it = a.scene.loads.find(type);
        if (it == a.scene.loads.end()) throw std::runtime_error("ground_preview: 'loads' has no type '" + type + "'");
        a.load = it->second;
    }
    return a;
}

Json field(const Json& with) {
    Asked a = asked(with);
    const auto c = a.plot().volume.field.config();
    Json r = Json::object();
    r.set("wide", count(uint64_t(c.size[0]))); r.set("deep", count(uint64_t(c.size[1])));
    r.set("cell", exactNumber(c.cell)); r.set("material", Json::string(c.material));
    return r;
}

Json run(const Json& with) {
    Asked a = asked(with);
    auto& plot = a.plot();
    World world;
    const Entity at = world.create(), walker = world.create();
    const Vec3 origin = plot.volume.origin;
    const auto before = plot.volume.field;
    world.add<ground::GroundVolume>(at, std::move(plot.volume));
    for (auto& b : plot.bodies) world.add<ground::GroundBody>(world.create(), ground::GroundBody{std::move(b), at});
    Transform start; start.pos = origin;
    world.add<Transform>(walker, start);
    world.add<ground::GroundWalker>(walker, ground::GroundWalker{.load = a.load});
    double deepest = 0;
    const Json& walk = with["walk"];
    for (int64_t k = with.getInt("times"); k > 0; --k) {
        world.get<ground::GroundWalker>(walker).known = false;
        for (size_t i = 0; i + 1 < walk.size(); i += 2) {
            auto& t = world.get<Transform>(walker);
            t.pos.x = origin.x + walk[i].fx(); t.pos.z = origin.z + walk[i + 1].fx();
            ground::stepGround(world, kRate);
            deepest = std::max(deepest, double(world.get<ground::GroundWalker>(walker).sink));
        }
    }
    const uint32_t prints = world.get<ground::GroundWalker>(walker).prints;
    world.get<ground::GroundWalker>(walker).load.kind = ground::GroundLoad::None;
    for (int64_t i = with.getInt("rest"); i > 0; --i) ground::stepGround(world, kRate);
    const auto& after = world.get<ground::GroundVolume>(at).field;
    const auto& size = after.config().size;
    double track = 0, rim = 0;
    uint64_t changed = 0;
    for (int z = 0; z < size[1]; ++z) for (int x = 0; x < size[0]; ++x) {
        const double moved = double(after.at(x, z) - before.at(x, z)) / ground::kMetre;
        track = std::max(track, -moved); rim = std::max(rim, moved);
        changed += std::abs(moved) > .001;
    }
    Json r = Json::object();
    r.set("prints", count(prints)); r.set("deepest", exactNumber(deepest)); r.set("track", exactNumber(track)); r.set("rim", exactNumber(rim));
    r.set("changed", count(changed));
    return r;
}

Json check(const Workspace& ws, const Json& section) {
    const auto s = ground::parseGround(section);
    for (const auto& [type, load] : s.loads) if (ws.project.rules.findType(type) < 0) throw std::runtime_error("ground.loads: unknown type '" + type + "'");
    size_t bodies = 0;
    for (const auto& f : s.fields) bodies += f.bodies.size();
    Json r = Json::object();
    r.set("fields", count(s.fields.size())); r.set("bodies", count(bodies));
    return r;
}

} // namespace

std::optional<Json> softGroundAnswer(const Workspace& ws, const std::string& what, const Json& with) {
    if (what == "ground.materials") return materials();
    if (what == "ground.field") return field(with);
    if (what == "ground.run") return run(with);
    if (what == "ground.check") return check(ws, with);
    return {};
}

} // namespace nemi::editor
