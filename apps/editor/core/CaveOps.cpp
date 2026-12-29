#include "CaveOps.h"

#include "TerraWeavePlanetCavernsDoc.h"
#include "Workspace.h"
#include "apps/editor/fledge/Call.h"

#include <cmath>
#include <memory>
#include <stdexcept>

namespace nemi::editor {
namespace {
using namespace terraweave::caverns;
constexpr const char* kFlat = "terraweaveCaverns";

Json whole(int64_t n) { return Json::number(n); }
Json idText(uint64_t id) { return Json::string(id ? std::to_string(id) : std::string()); }

Json bodies(const MapData& map) {
    Json out = Json::array();
    for (const auto& b : map.bodies) {
        const auto kind = b.meta.getStr("kind", "planet");
        if (!b.surface() || (kind != "planet" && kind != "moon")) continue;
        Json one = Json::object();
        one.set("id", Json::string(b.id));
        one.set("faceSize", whole(b.faceSize));
        one.set("maxExtentCm", whole((b.meta.getFx("radius", Real::fromInt(32)) * Real::fromRatio(100, 8)).floorInt()));
        out.push(std::move(one));
    }
    return out;
}

Json openCaves(const MapData& map) {
    Json out = Json::object();
    if (!map.planet()) {
        const Json& saved = map.extra[kFlat];
        out.set("volume", caveSnapshotToJson(caveSnapshotFromJson(saved)));
        if (saved.isNull()) out.set("fresh", Json::fromBool(true));
        return out;
    }
    const auto set = planet_caves::readRegions(map);
    Json charts = Json::array();
    for (const auto& [id, region] : set.regions) {
        Json one = Json::object();
        one.set("anchor", cavePlanetAnchorToJson(region.anchor));
        one.set("volume", caveSnapshotToJson(region.volume));
        one.set("id", idText(id));
        charts.push(std::move(one));
    }
    out.set("charts", std::move(charts));
    out.set("active", idText(set.active));
    out.set("next", whole(int64_t(set.next)));
    out.set("volume", caveSnapshotToJson({}));   // where no chart is chosen
    out.set("bodies", bodies(map));
    if (map.extra[planet_caves::key].getInt("version", 0) == 2) out.set("many", Json::fromBool(true));
    return out;
}

// What a ray looks at, kept between calls: a pointer moves often, the caves change seldom.
struct Seen {
    std::string document, project, map, anchor;
    std::shared_ptr<const CaveSnapshotSpatialIndex> index;
    uint64_t revision = 0;
    std::optional<std::vector<double>> ground;
};

CaveRayCm rayOf(const Json& with) {
    const auto n = [&](size_t i) { return with[i].integer(); };
    return {{n(0), n(1), n(2)}, int32_t(n(3)), int32_t(n(4)), int32_t(n(5))};
}

// The size of the open chart, nothing on a flat map; makes the index of the caves ready.
Json chart(Workspace& ws, Seen& seen) {
    const auto& map = ws.map.data;
    const bool planet = map.planet();
    std::optional<planet_caves::Region> region;
    if (planet) region = planet_caves::read(map);
    const Json authored = planet ? caveSnapshotToJson(region->volume) : map.extra[kFlat];
    auto text = authored.dump(-1);
    if (!seen.index || seen.document != text) {
        seen.index = std::make_shared<const CaveSnapshotSpatialIndex>(std::make_shared<const CaveVolumeSnapshot>(caveSnapshotFromJson(authored)));
        seen.document = std::move(text);
    }
    return planet ? whole(region->anchor.halfExtentCm) : Json();
}

Json wall(const Seen& seen, const Json& with) {
    const auto hit = raycastCaveSurface(*seen.index, rayOf(with), with[size_t(6)].integer(), with[size_t(7)].integer());
    Json out = Json::array();
    if (hit) for (const int64_t v : {hit->point.x, hit->point.y, hit->point.z}) out.push(whole(v));
    return out;
}

Json ground(Workspace& ws, Seen& seen, const Json& with) {
    const auto anchor = planet_caves::readAnchor(ws.map.data);
    const auto text = cavePlanetAnchorToJson(anchor).dump(-1);
    if (!seen.ground || seen.project != ws.project.dir || seen.map != ws.map.path || seen.anchor != text || seen.revision != ws.map.revision) {
        const auto patch = planet_caves::captureLocalSurface(ws.map.data, anchor, ws.map.revision);
        std::vector<double> corners;
        corners.reserve(patch.chartTriangles.size() * 9);
        for (const auto& t : patch.chartTriangles)
            for (const Vec3& p : {t.a, t.b, t.c})
                for (const Real v : {p.x, p.y, p.z}) corners.push_back(v.toDouble() * 100.0);
        seen.ground = std::move(corners);
        seen.project = ws.project.dir;
        seen.map = ws.map.path;
        seen.anchor = text;
        seen.revision = ws.map.revision;
    }
    std::vector<int64_t> ray;
    for (const Json& v : with.items()) ray.push_back(v.integer());
    const double way = (double(ray[3]) * double(ray[3]) + double(ray[4]) * double(ray[4]) + double(ray[5]) * double(ray[5])) / double(1LL << 40);
    if (std::abs(way - 1.0) > 0.008) throw std::invalid_argument("Caverns surface ray direction");
    const fledge::detail::BriefEditorMemory memory;
    const auto found = nemi_editor_fdg_cave_ground({ray.data(), int64_t(ray.size())}, {seen.ground->data(), int64_t(seen.ground->size())});
    Json out = Json::array();
    for (int64_t i = 0; i < found.len; ++i) out.push(whole(found.ptr[i]));
    return out;
}

Json shaft(const MapDoc& map, const Json& with) {
    const auto n = [&](size_t i) { return with[i].integer(); };
    const auto anchor = planet_caves::readAnchor(map.data);
    const auto e = makeCavePlanetEntrance(planet_caves::frameForDocument(map.data, anchor), planet_caves::captureLocalSurface(map.data, anchor, map.revision),
        uint64_t(n(0)), n(1), n(2), int32_t(n(3)), int32_t(n(4)));
    Json out = Json::object();
    out.set("id", whole(int64_t(e.id)));
    out.set("xCm", whole(e.xCm));
    out.set("zCm", whole(e.zCm));
    out.set("surfaceYcm", whole(e.surfaceYcm));
    out.set("caveYcm", whole(e.caveYcm));
    out.set("radiusCm", whole(e.radiusCm));
    return out;
}
} // namespace

std::optional<Json> caveAnswer(Workspace& ws, const std::string& what, const Json& with) {
    static thread_local Seen seen;
    const auto& map = ws.map.data;
    if (what == "caves.open") return openCaves(map);
    if (what == "caves.chart") return chart(ws, seen);
    if (what == "caves.wall") return wall(seen, with);
    if (what == "caves.ground") return ground(ws, seen, with);
    if (what == "caves.shaft") return shaft(ws.map, with);
    if (what == "caves.anchor") {
        const auto anchor = cavePlanetAnchorFromJson(with);
        planet_caves::validateAnchor(map, anchor);
        Json out = Json::object();
        out.set("anchor", cavePlanetAnchorToJson(anchor));
        out.set("volume", caveSnapshotToJson({}));
        return out;
    }
    if (what == "caves.check") {
        if (map.planet()) (void)planet_caves::readRegions(map, with);
        else (void)caveSnapshotFromJson(with);
        return Json::fromBool(true);
    }
    return {};
}

} // namespace nemi::editor
