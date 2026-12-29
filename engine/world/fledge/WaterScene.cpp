// water_scene.fdg for the waters, waterfalls and wind of a WorldScene.
#include "engine/fledge/Call.h"
#include "engine/world/NereidCascadeScene.h"
#include "engine/world/NereidUnderwaterView.h"
#include "engine/world/NereidWindField.h"
#include <cstddef>

namespace nemi::world {
using fledge::detail::Items;
using fledge::detail::SmallMemory;
using fledge::detail::items;
using fledge::detail::pick;
using fledge::detail::value;
using namespace lib::nereid;

#define PICK(name) pick<Real>(nemi_fdg_scene_##name, nemi_fdg_scene_##name##_float)

namespace {
// What a water covers, as water_scene.fdg wants it.
struct Ground {
    int kind = -1; // NOWHERE
    std::array<Real, 5> place{};
    std::span<const Real> nodes;
};
Ground groundOf(const WaterBodyComponent& body, const WaterGeometryComponent* geometry) {
    Ground g{-1, {body.center.x, body.center.z, body.halfExtents.x, body.halfExtents.y, body.radius}, {}};
    if (geometry && geometry->enabled) {
        g.nodes = waterShape(*geometry);
        g.kind = geometry->kind == WaterGeometryKind::Polygon ? 3 : geometry->kind == WaterGeometryKind::RiverSpline ? 4 : -1;
    } else if (body.footprint <= WaterFootprint::Disc) {
        g.kind = body.footprint == WaterFootprint::Infinite ? 0 : body.footprint == WaterFootprint::Box ? 1 : 2;
    }
    return g;
}
Ground groundOf(const NereidSceneSurface& s) { return groundOf(s.body, s.useGeometry ? &s.geometry : nullptr); }

// The box around it: anything that is no river and no box counts like a circle or a lake, as the authored numbers say.
bool boundsOf(const NereidSceneSurface& s, std::array<double, 4>& out) {
    Ground g = groundOf(s);
    if (s.useGeometry && s.geometry.enabled) g.kind = s.geometry.kind == WaterGeometryKind::RiverSpline ? 4 : 3;
    else g.kind = s.body.footprint == WaterFootprint::Box ? 1 : 2;
    const SmallMemory memory;
    return PICK(water_bounds)(g.kind, items(std::span(g.place)), items(g.nodes), items(std::span(out)));
}

std::span<const Real> pointsOf(const WaterCascadeComponent& fall) {
    static_assert(sizeof(WaterCascadePoint) == 4 * sizeof(Real));
    return {reinterpret_cast<const Real*>(fall.points.data()), fall.points.size() * 4};
}
std::optional<WaterCascadePoint> beyond(const WaterCascadeComponent& fall, bool foot, float far, Real level) {
    WaterCascadePoint out;
    const SmallMemory memory;
    if (!PICK(fall_beyond)(items(pointsOf(fall)), value(fall.widthAxis.x), value(fall.widthAxis.y), foot, far, value(level), Items{&out, 4, sizeof(Real)})) return {};
    return out;
}
bool canJoin(const NereidCascadeSource& s, float least) {
    const size_t n = s.cascade.points.size();
    return n >= 2 && n <= 126 && std::isfinite(s.joinLength) && s.joinLength > 0 && s.joinLength >= least && s.joinLength <= 50.f;
}
WaterCascadeComponent joined(const NereidCascadeSource& s, const std::optional<WaterCascadePoint>& top, const std::optional<WaterCascadePoint>& foot) {
    WaterCascadeComponent out = s.cascade;
    if (top) out.points.insert(out.points.begin(), *top);
    if (foot) out.points.push_back(*foot);
    return out;
}
} // namespace

bool NereidWaterScene::visibleFrom(const NereidSceneSurface& s, const Vec3* observer, float distance) {
    if (!s.body.enabled) return false;
    if (!observer || distance <= 0) return true;
    if ((!s.useGeometry || !s.geometry.enabled) && s.body.footprint == WaterFootprint::Infinite) return true;
    std::array<double, 4> box{};
    if (!boundsOf(s, box)) return false;
    const SmallMemory memory;
    return nemi_fdg_scene_water_within(items(std::span(box)), observer->x.toDouble(), observer->z.toDouble(), distance);
}

WaterSurfaceLod NereidWaterScene::selectedLod(const NereidSceneSurface& s, const Vec3* observer, std::optional<WaterSurfaceLod> previous, float governorScale) {
    if (!s.autoLod || !observer) return s.mesh.lod;
    if (!s.useGeometry && s.body.footprint == WaterFootprint::Infinite) return s.mesh.lod;
    const double x = observer->x.toDouble(), z = observer->z.toDouble();
    double cx = s.body.center.x.toDouble(), cz = s.body.center.z.toDouble();
    std::array<double, 4> box{};
    if (s.useGeometry && s.geometry.enabled && boundsOf(s, box)) {
        cx = std::clamp(x, box[0], box[1]);
        cz = std::clamp(z, box[2], box[3]);
    }
    const auto fixed = [](double v) { return fromQ16(int64_t(std::llround(v * kQ16One))); };
    const Real height = s.body.surfaceY + (s.mesh.useGrade ? waterGradeOffset(s.mesh.grade, {fixed(cx), {}, fixed(cz)}) : 0_fx);
    const double dx = cx - x, dy = height.toDouble() - observer->y.toDouble(), dz = cz - z;
    const SmallMemory memory;
    return WaterSurfaceLod(nemi_fdg_scene_water_detail(std::sqrt(dx * dx + dy * dy + dz * dz), s.mediumDistance, s.farDistance, s.lodHysteresis,
                                                       previous ? int(*previous) : -1, governorScale));
}

WaterCascadeComponent connectedNereidCascade(const NereidCascadeSource& source, std::optional<Real> inletLevel, std::optional<Real> outletLevel) {
    if (!canJoin(source, 0)) return source.cascade;
    std::optional<WaterCascadePoint> top, foot;
    if (source.inletWaterId && inletLevel) top = beyond(source.cascade, false, source.joinLength, *inletLevel);
    if (source.outletWaterId && outletLevel) foot = beyond(source.cascade, true, source.joinLength, *outletLevel);
    return joined(source, top, foot);
}

WaterCascadeComponent connectedNereidCascade(const NereidCascadeSource& source, const NereidSceneSurface* inlet, const NereidSceneSurface* outlet) {
    if (!canJoin(source, 0.1f)) return source.cascade;
    const auto end = [&](uint64_t id, const NereidSceneSurface* water, bool foot) -> std::optional<WaterCascadePoint> {
        if (!id || !water || !water->body.enabled) return {};
        auto p = beyond(source.cascade, foot, source.joinLength, water->body.surfaceY);
        if (!p) return {};
        Ground g = groundOf(*water);
        if (water->body.surfaceY <= water->body.bottomY && source.requireFootprint) return {};
        const bool river = g.kind == 4 && validWaterGeometry(water->geometry);
        const Vec2 axis = source.cascade.widthAxis;
        const SmallMemory memory;
        const bool fits = PICK(fall_fit)(g.kind, items(std::span(g.place)), items(g.nodes), river, Items{&*p, 4, sizeof(Real)}, value(axis.x), value(axis.y),
                                         source.joinWidthBlend, source.requireFootprint);
        return fits ? p : std::nullopt;
    };
    return joined(source, end(source.inletWaterId, inlet, false), end(source.outletWaterId, outlet, true));
}

void whitenNereidSeam(WaterCascadeMesh& mesh, int steps, bool foot) {
    static_assert(sizeof(WaterCascadeVertex) == sizeof(FallPoint));
    const SmallMemory memory;
    nemi_fdg_scene_fall_seam(items(std::span(mesh.vertices)), steps, foot);
}

NereidVisualWind normalizeNereidWind(NereidVisualWind in) {
    static_assert(sizeof(NereidVisualWind) == sizeof(WaterWind) && offsetof(NereidVisualWind, coupling) == offsetof(WaterWind, takes));
    const SmallMemory memory;
    return value(nemi_fdg_scene_wind_sane(value(in)));
}
bool validNereidWindZone(const NereidWindZone& zone) {
    static_assert(sizeof(NereidWindZone) == sizeof(WaterGust) && offsetof(NereidWindZone, wind) == offsetof(WaterGust, wind) &&
                  offsetof(NereidWindZone, influence) == offsetof(WaterGust, share));
    const SmallMemory memory;
    return nemi_fdg_scene_wind_good(value(zone));
}
NereidVisualWind NereidVisualWindField::sample(double x, double z) const {
    const SmallMemory memory;
    return value(nemi_fdg_scene_wind(value(base_), items(std::span(zones_)), x, z));
}

float nereidUnderwaterBlend(double depth) { const SmallMemory memory; return nemi_fdg_scene_sunk(depth); }
float nereidUnderwaterLight(double depth, float absorption) { const SmallMemory memory; return nemi_fdg_scene_sunk_light(depth, absorption); }
} // namespace nemi::world
