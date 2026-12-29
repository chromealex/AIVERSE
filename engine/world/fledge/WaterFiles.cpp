// The C++ side of engine/fledge/water_files.fdg: the row of numbers is taken in the order in which it is written there.
#include "engine/world/NereidCascadeManifest.h"
#include "engine/world/NereidConfluenceManifest.h"
#include "engine/world/NereidWaterManifest.h"
#include "engine/fledge/Call.h"
#include <cmath>
#include <map>

namespace nemi::world {
using namespace fledge::detail;
using namespace lib::nereid;

namespace {
enum { Contacts, Waters, Falls, Mouths };

// Documents one after another and where each begins.
struct Documents {
    JsonRows rows;
    std::vector<int32_t> roots;
    void add(const Json& j) { roots.push_back(int32_t(rows.rows.size())), rows.add(j); }
};

// The water of the map, then transform, place and water of each entity that has one.
Documents watersOf(const Json& map) {
    Documents out;
    if (map.has("nereidWater")) out.add(map["nereidWater"]);
    else out.roots.push_back(-1);
    for (const auto& entity : map["entities"].items()) {
        const auto& parts = entity["components"];
        if (parts.has("NereidWater")) out.add(parts["Transform"]), out.add(entity["pos"]), out.add(parts["NereidWater"]);
    }
    return out;
}

Documents only(const Json& j) {
    Documents out;
    out.add(j);
    return out;
}

class Row {
public:
    Row(const Documents& from, int32_t what) {
        const auto& rows = from.rows;
        const ThreadMemory memory;
        fl_arr_f64 row{};
        const auto letters = items(std::span(reinterpret_cast<const uint8_t*>(rows.texts.data()), rows.texts.size()));
        if (pick<Real>(nemi_fdg_water_file, nemi_fdg_water_file_float)(letters, items(std::span(rows.rows)), items(std::span(from.roots)), what, &row)) throw JsonError(nemi_fdg_error());
        numbers_ = copiedAs<double>(row);
    }
    bool empty() const { return numbers_.empty(); }
    // What the document does not say keeps its value.
    template <class... T> void take(T&... to) { (one(to), ...); }
    template <class T> T next() {
        T to{};
        one(to);
        return to;
    }
    // A list of points with Reals only.
    template <class T> void list(std::vector<T>& to) { list(to, size_t(next<int64_t>())); }
    template <class T> void list(std::vector<T>& to, size_t count) {
        to.resize(count);
        for (T& item : to)
            for (Real& x : std::span(reinterpret_cast<Real*>(&item), sizeof(T) / sizeof(Real))) one(x);
    }

private:
    template <class T> void one(T& to) {
        const double x = numbers_[at_++];
        if (std::isnan(x)) return;
        if constexpr (std::is_same_v<T, Fixed>) to = T::fromRatio(int64_t(x * 65536.0), 65536);
        else if constexpr (std::is_same_v<T, FloatReal>) to = T::fromDouble(x);
        else if constexpr (std::is_same_v<T, bool>) to = x != 0;
        else to = T(x);
    }
    void one(Vec2& to) { take(to.x, to.y); }
    void one(Vec3& to) { take(to.x, to.y, to.z); }
    std::vector<double> numbers_;
    size_t at_ = 0;
};

NereidContact contact(Row& row) {
    NereidContact s;
    int form = 0;
    row.take(s.id, s.body.kind, form, s.body.enabled, s.body.surfaceY, s.body.bottomY, s.body.center, s.body.flow, s.body.priority, s.body.halfExtents, s.body.radius);
    s.useGeometry = form < 0;
    if (s.useGeometry) s.geometry.kind = form == -1 ? WaterGeometryKind::Polygon : WaterGeometryKind::RiverSpline;
    else s.body.footprint = WaterFootprint(form);
    row.list(s.geometry.points);
    if ((s.useCurrentField = row.next<bool>())) {
        row.take(s.currentField.enabled, s.currentField.bankFade);
        row.list(s.currentField.nodes);
    }
    const int eddies = row.next<int>();
    if ((s.useVortices = eddies >= 0)) row.list(s.vortices.vortices, size_t(eddies));
    if ((s.useGrade = row.next<bool>())) row.take(s.grade.origin, s.grade.risePerMetre, s.grade.responseSeconds, s.grade.maxSpeed, s.grade.automaticCurrent);
    return s;
}

NereidSceneSurface surface(Row& row) {
    NereidSceneSurface s;
    auto known = contact(row);
    s.id = known.id, s.body = known.body;
    s.geometry = std::move(known.geometry), s.useGeometry = known.useGeometry;
    s.currentField = std::move(known.currentField), s.useCurrentField = known.useCurrentField;
    s.vortices = std::move(known.vortices), s.useVortices = known.useVortices;
    s.mesh.grade = known.grade, s.mesh.useGrade = known.useGrade;
    row.take(s.mesh.lod, s.autoLod, s.mediumDistance, s.farDistance, s.lodHysteresis, s.mesh.oceanPatchRadius, s.mesh.oceanRings, s.mesh.oceanInnerCell,
             s.mesh.oceanInnerCells, s.mesh.uvScale, s.mesh.foamWidth, s.mesh.rippleTileGrid, s.mesh.maxVertices, s.waves.enabled);
    if (s.waves.enabled) row.take(s.waves.wind, s.waves.direction, s.waves.swell, s.waves.clarity, s.waves.gravity, s.waves.seed);
    auto& v = s.style;
    row.take(v.deepR, v.deepG, v.deepB, v.foamR, v.foamG, v.foamB, v.opacity, v.specular, v.foamStrength, v.refractionStrength, v.absorption, v.shoreFoamDepth,
             v.depthTint, v.underwaterDistortion, v.underwaterScattering, v.turbidity, v.siltR, v.siltG, v.siltB, v.rapidFoamStrength, v.rapidFlowThreshold,
             v.rapidNoiseScale, v.rapidFoamR, v.rapidFoamG, v.rapidFoamB, v.rapidDetail);
    return s;
}
} // namespace

std::vector<NereidContact> readNereidContacts(const Json& map) {
    Row row(watersOf(map), Contacts);
    std::vector<NereidContact> out(row.empty() ? 0 : row.next<size_t>());
    for (auto& s : out) s = contact(row);
    return out;
}

std::string nereidWaterText(const Json& map) {
    std::string out = map["nereidWater"].dump();
    for (const auto& entity : map["entities"].items()) {
        const auto& parts = entity["components"];
        if (parts.has("NereidWater")) out += parts["Transform"].dump() + entity["pos"].dump() + parts["NereidWater"].dump();
    }
    return out;
}

NereidManifest parseNereidWaterManifest(const Json& root) {
    NereidManifest out;
    Row row(watersOf(root), Waters);
    if (row.empty()) return out;
    row.take(out.maxUploadsPerFrame, out.asyncPrepare, out.maxStagingBytes, out.maxEstimatedUploadBytes, out.visibilityRange);
    out.surfaces.resize(row.next<size_t>());
    for (auto& s : out.surfaces) s = surface(row);
    return out;
}

NereidCascadeManifest parseNereidCascadeManifest(const Json& root) {
    NereidCascadeManifest out;
    if (!root.has("nereidCascades")) return out;
    Row row(only(root["nereidCascades"]), Falls);
    row.take(out.maxUploadsPerFrame);
    out.sources.resize(row.next<size_t>());
    for (auto& s : out.sources) {
        row.take(s.id, s.inletWaterId, s.outletWaterId, s.joinLength, s.joinWidthBlend, s.requireFootprint);
        if ((s.useFlowPolicy = row.next<bool>())) row.take(s.flowPolicy.enabled, s.flowPolicy.radius, s.flowPolicy.blend, s.flowPolicy.speedLimit);
        auto& c = s.cascade;
        row.take(c.enabled, c.foam, c.speed, c.widthAxis);
        row.list(c.points);
        auto& v = s.style;
        row.take(s.options.stepsPerSegment, s.options.maxVertices, s.options.uvScale, v.deepR, v.deepG, v.deepB, v.foamR, v.foamG, v.foamB, v.turbidity, v.siltR,
                 v.siltG, v.siltB, v.opacity, v.specular, v.foamStrength, v.refractionStrength);
    }
    return out;
}

NereidConfluenceManifest parseNereidConfluenceManifest(const Json& root, const std::vector<NereidSceneSurface>& waterBodies) {
    NereidConfluenceManifest out;
    if (!root.has("nereidConfluences")) return out;
    Row row(only(root["nereidConfluences"]), Mouths);
    // Waters without a name in the document cannot be linked: their numbers change with their order.
    std::map<uint64_t, const NereidSceneSurface*> byId;
    for (const auto& water : waterBodies)
        if (water.id && !byId.emplace(water.id, &water).second) throw JsonError("nereidConfluences: duplicate water source ID");
    for (size_t left = row.next<size_t>(); left; --left) {
        NereidConfluenceSource s;
        auto& flow = s.junction;
        row.take(s.id, flow.enabled, s.outletWaterId, flow.inletCount);
        const auto linked = std::span(s.inletWaterIds).first(flow.inletCount);
        for (auto& id : linked) row.take(id);
        row.take(flow.mouth, flow.radius, flow.blend, flow.speedLimit);
        const auto check = [&](uint64_t id) {
            const auto found = byId.find(id);
            if (found == byId.end()) throw JsonError("nereidConfluences: unknown water ID (use explicit nereidWater.surfaces.id)");
            const auto& water = *found->second;
            if (!coversWaterBody(water.body, water.useGeometry ? &water.geometry : nullptr, flow.mouth))
                throw JsonError("nereidConfluences: mouth lies outside linked water");
        };
        check(s.outletWaterId); // also of those that are switched off
        for (const auto id : linked) check(id);
        if (flow.enabled) out.sources.push_back(std::move(s));
    }
    return out;
}
} // namespace nemi::world
