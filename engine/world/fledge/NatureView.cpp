// engine/world/PhysisNaturePresentation.h and PhysisNatureRuntimeConfig.h in Fledge: nature_view.fdg, nature_places.fdg.
#include "engine/fledge/Call.h"
#include "engine/fledge/RulesDoc.h"
#include "engine/world/PhysisNatureRuntimeConfig.h"
#include <exception>

namespace nemi::world {
using namespace fledge::detail;
#define CALL(name) pick<Real>(nemi_fdg_##name, nemi_fdg_##name##_float)
namespace {
using nature_detail::toF;
float clamp01(float v) { return std::isfinite(v) ? std::clamp(v, 0.f, 1.f) : 0.f; }
FieldGrid grid(const NaturePresentationFrame& f) {
    return {.size = f.cellSize, .x0 = f.originX, .z0 = f.originZ, .wide = f.valid ? f.width : 0, .long_ = f.valid ? f.height : 0};
}
// What the ground's function throws waits here until the Fledge call is over.
struct Asked {
    const std::function<float(float, float)>& height;
    std::exception_ptr thrown;
    static float at(void* user, float x, float z) {
        auto& a = *static_cast<Asked*>(user);
        if (a.thrown) return 0;
        try {
            return a.height(x, z);
        } catch (...) {
            a.thrown = std::current_exception();
            return 0;
        }
    }
};
} // namespace

// Calls without a Memory leave nothing.
NatureGroundSample NaturePresentationFrame::sample(float x, float z) const {
    const FieldLook s = nemi_fdg_field_look(grid(*this), items(std::span(cells)), x, z);
    return {s.fire, s.charred, s.wetness, s.snow, s.wind_x, s.wind_z, s.there != 0};
}
float NaturePresentationFrame::elevationAt(float x, float z) const {
    return nemi_fdg_field_height(grid(*this), items(std::span(cells)), x, z);
}
std::uint64_t NaturePresentationFrame::signature(float minX, float minZ, float maxX, float maxZ) const {
    return nemi_fdg_field_signature(grid(*this), items(std::span(cells)), minX, minZ, maxX, maxZ);
}
NatureGroundSample blendNatureSample(const NatureGroundSample& a, const NatureGroundSample& b, float t) {
    if (!a.valid) return b;
    if (!b.valid) return a;
    t = std::clamp(t, 0.f, 1.f);
    const auto l = [t](float x, float y) { return x + (y - x) * t; };
    return {l(a.fire, b.fire), l(a.charred, b.charred), l(a.wetness, b.wetness), l(a.snow, b.snow), l(a.windX, b.windX), l(a.windZ, b.windZ), true};
}

namespace {
// Flames by key, their spacing, the burning area and the groups, from the fire of the cells.
void addFlames(NaturePresentationFrame& f, const NaturePresentationPolicy& policy) {
    const FlameRules rules{.seed = f.seed, .step = policy.flameSpacingMeters, .flame = policy.flameThreshold, .smoke = policy.smokeThreshold,
                           .most = int(std::min(policy.maxFlames, 0x7fffffffu)), .places = int(std::min(policy.maxLatticeSamples, 0x7fffffffu)),
                           .tiles = policy.clusterCells, .groups = int(std::min(policy.maxClusters, 0x7fffffffu))};
    Asked asked{policy.groundHeight, nullptr};
    float step[2] = {f.flameSpacing, f.burningArea};
    const ThreadMemory memory;
    const auto points = nemi_fdg_field_flames(grid(f), items(std::span(f.cells)), rules, view(step), !policy.groundHeight, {Asked::at, &asked});
    if (asked.thrown) std::rethrow_exception(asked.thrown);
    f.flames = copiedAs<NatureFlamePoint>(points);
    f.flameSpacing = step[0];
    f.burningArea = step[1];
    f.clusters = copiedAs<NatureFireCluster>(nemi_fdg_flame_groups(f.cellSize, rules, f.flameSpacing, points));
}
// Cell indices with the change of the ground in metres, upwards.
struct ScourChange { std::int32_t x, z; float delta; };
std::vector<NatureScourPoint> scourBlocks(const std::vector<ScourChange>& cells, std::int32_t cellMeters, float minX, float minZ, float maxX, float maxZ) {
    const ThreadMemory memory;
    return copiedAs<NatureScourPoint>(nemi_fdg_scoured(items(std::span(cells)), cellMeters, minX, minZ, maxX, maxZ));
}
} // namespace

NaturePresentationFrame buildNaturePresentation(const World& world, const NaturePresentationPolicy& policy) {
    NaturePresentationFrame f;
    const auto* state = world.resourceConst<physis::State>();
    if (!state || state->settings.cellSizeMeters <= 0) return f;
    if (!std::isfinite(policy.centerX) || !std::isfinite(policy.centerZ) ||
        !std::isfinite(policy.radiusMeters) || policy.radiusMeters <= 0 ||
        policy.maxRegionCells < 2 || policy.maxRegionCells > 512)
        throw std::invalid_argument("PHYSIS presentation region");
    const auto& s = state->settings;
    const float cs = float(s.cellSizeMeters);
    f.cellSize = cs;
    f.tick = state->tick;
    f.seed = s.seed;
    f.hasDisasters = world.resourceConst<physis::DisasterState>() != nullptr;

    // Region in grid coordinates, +1 cell border for bilinear sampling,
    // clamped to the PHYSIS grid and to maxRegionCells.
    const FieldGrid part = nemi_fdg_field_region({.size = cs, .x0 = s.originX, .z0 = s.originZ, .wide = s.width, .long_ = s.height}, policy.centerX, policy.centerZ,
                                                 policy.radiusMeters, policy.maxRegionCells);
    f.originX = part.x0;
    f.originZ = part.z0;
    f.width = part.wide;
    f.height = part.long_;
    if (f.width <= 0 || f.height <= 0) return f;
    const std::size_t n = std::size_t(f.width) * std::size_t(f.height);
    f.cells.assign(n, {});
    for (std::int32_t lz = 0; lz < f.height; ++lz)
        for (std::int32_t lx = 0; lx < f.width; ++lx) {
            const std::int32_t gx = f.originX + lx, gz = f.originZ + lz;
            const Entity e = physis::cellAt(world, gx, gz);
            if (e == kNullEntity) continue;
            const auto i = std::size_t(lz) * std::size_t(f.width) + std::size_t(lx);
            const auto* cell = world.tryGetConst<physis::Cell>(e);
            const auto* surface = world.tryGetConst<physis::Surface>(e);
            if (!cell) continue;
            auto& at = f.cells[i];
            at.present = 1;
            at.elevation = toF(cell->elevation);
            if (surface) {
                at.wetness = clamp01(toF(surface->wetness));
                at.snow = clamp01(toF(surface->snowpack) * 4.f);
            }
            if (const auto* hz = world.tryGetConst<physis::HazardCell>(e)) {
                at.fire = clamp01(toF(hz->fire));
                at.charred = clamp01(1.f - toF(hz->fuel));
            }
            // windWithStormsAt = cell atmosphere wind + WindZones - WindShelters
            // + storm / tornado vortices, at cell centre, 2 m above the PHYSIS
            // elevation (grass height).
            const Vec3 p{Real::fromInt(std::int64_t(gx) * s.cellSizeMeters) +
                             Real::fromRatio(s.cellSizeMeters, 2),
                         cell->elevation + Real::fromInt(2),
                         Real::fromInt(std::int64_t(gz) * s.cellSizeMeters) +
                             Real::fromRatio(s.cellSizeMeters, 2)};
            const Vec3 w = physis::windWithStormsAt(world, p);
            at.windX = toF(w.x);
            at.windZ = toF(w.z);
        }
    const WindTold wind = nemi_fdg_field_wind_told(items(std::span(f.cells)));
    f.meanWindX = wind.x;
    f.meanWindZ = wind.z;
    f.maxWindSpeed = wind.most;
    f.valid = true;

    // Tornadoes touching the region (their outer ring may reach in from outside).
    {
        const float minX = float(f.originX) * cs, minZ = float(f.originZ) * cs;
        const float maxX = minX + float(f.width) * cs, maxZ = minZ + float(f.height) * cs;
        world.eachExistingConst<physis::TornadoTrack>([&](Entity e, const physis::TornadoTrack& t) {
            const auto* st = world.tryGetConst<physis::StormEvent>(e);
            if (!st || !physis::isTornado(*st) || t.intensity <= Real{}) return;
            NatureTornado n;
            n.key = e.packed();
            n.x = toF(st->center.x); n.y = toF(st->center.y); n.z = toF(st->center.z);
            n.coreRadius = toF(st->eyeRadiusMeters);
            n.outerRadius = toF(st->outerRadiusMeters);
            n.height = toF(st->heightMeters);
            n.intensity = clamp01(toF(t.intensity));
            n.tangentialWind = toF(st->tangentialWind);
            n.updraft = toF(st->updraft);
            n.moveX = toF(t.lastMove.x); n.moveZ = toF(t.lastMove.z);
            n.clockwise = st->clockwise;
            if (const auto* nat = world.tryGetConst<physis::TornadoNature>(e)) {
                n.fireness = clamp01(toF(nat->fireness));
                n.spray = clamp01(toF(nat->spray));
                n.soil = std::max(0.f, toF(nat->soil));
                n.waterspout = nat->waterspout;
                n.overWater = nat->overWater;
            }
            const float reach = n.outerRadius + policy.radiusMeters;
            if (n.x < minX - reach || n.x > maxX + reach || n.z < minZ - reach || n.z > maxZ + reach) return;
            if (!std::isfinite(n.x) || !std::isfinite(n.z)) return;
            if (policy.groundHeight) {
                const float g = policy.groundHeight(n.x, n.z);
                if (std::isfinite(g)) n.y = g;
            }
            f.tornadoes.push_back(n);
        });
        std::sort(f.tornadoes.begin(), f.tornadoes.end(),
                  [](const auto& a, const auto& b) { return a.key < b.key; });
        if (const auto* field = world.resourceConst<physis::TornadoDebrisField>())
            for (const auto& p : field->pieces) {
                NatureDebrisPoint d;
                d.key = p.id;
                d.x = toF(p.position.x); d.y = toF(p.position.y); d.z = toF(p.position.z);
                if (d.x < minX || d.x > maxX || d.z < minZ || d.z > maxZ) continue;
                d.vx = toF(p.velocity.x); d.vy = toF(p.velocity.y); d.vz = toF(p.velocity.z);
                d.size = std::clamp(std::sqrt(std::max(0.f, toF(p.areaSqMeters))) * 1.4f, 0.08f, 2.f);
                d.airborne = p.airborne;
                f.debris.push_back(d);
                if (f.debris.size() >= 256) break;
            }
        if (const auto* field = world.resourceConst<physis::TornadoEmberField>())
            for (const auto& p : field->embers) {
                NatureEmberPoint d;
                d.key = p.id;
                d.x = toF(p.position.x); d.y = toF(p.position.y); d.z = toF(p.position.z);
                if (d.x < minX || d.x > maxX || d.z < minZ || d.z > maxZ) continue;
                d.vx = toF(p.velocity.x); d.vy = toF(p.velocity.y); d.vz = toF(p.velocity.z);
                f.embers.push_back(d);
                if (f.embers.size() >= 256) break;
            }
        // Scour blocks (>= 2 m): mean change of the touched scour cells.
        if (const auto* field = world.resourceConst<physis::GroundScourField>();
            field && field->cellMeters > 0 && !field->cells.empty()) {
            f.scourRevision = field->revision;
            std::vector<ScourChange> cells;
            cells.reserve(field->cells.size());
            for (const auto& c : field->cells) cells.push_back({c.x, c.z, toF(c.delta)});
            f.scour = scourBlocks(cells, field->cellMeters, minX, minZ, maxX, maxZ);
        }
    }
    if (f.hasDisasters) addFlames(f, policy);
    return f;
}

// ---- What a map says and the wind for plants and water ------------------------------------------------

std::optional<NatureRuntimeConfig> natureRuntimeConfigFromMap(const Json& map) {
    NatureRuntimeConfig c;
    const ThreadMemory memory;
    const fledge::RulesDoc doc(map);
    NatureRules r{};
    if (CALL(nature_rules)(doc.texts(), doc.spots(), doc.hears(), doc.tell(),
                           {.radius = c.radiusMeters, .drift = c.fxWindScale, .cells = c.maxRegionCells, .nodes = c.windFieldNodes, .on = true, .fx = c.fx, .audio = c.audio,
                            .plants = c.vegetationWind, .water = c.waterWind, .sky = c.sky, .tornado = c.tornado, .weather = c.weather},
                           &r) != 0) {
        const std::string what = nemi_fdg_error();
        if (what.starts_with("number '")) throw JsonError(what);
        if (what.starts_with("PHYSIS presentation bounds") || what.starts_with("PHYSIS presentation windFieldNodes")) throw std::out_of_range(what);
        throw std::invalid_argument(what);
    }
    if (!r.on) return std::nullopt;
    return NatureRuntimeConfig{r.fx, r.audio, r.plants, r.water, r.sky, r.tornado, r.weather, r.radius, r.cells, r.drift, r.nodes};
}

namespace nature_runtime_detail {
std::uint32_t gustPermille(float speed) { return std::uint32_t(nemi_fdg_field_gust(speed)); }

void tornadoWaterWind(const NaturePresentationFrame& f, float focusX, float focusZ, Vec3& wind) {
    if (f.tornadoes.empty()) return;
    std::vector<float> rows;
    for (const auto& t : f.tornadoes) rows.insert(rows.end(), {t.x, t.z, t.outerRadius, t.tangentialWind, t.clockwise ? 1.f : 0.f});
    const SwirlWind w = nemi_fdg_field_swirl(items(std::span(rows)), focusX, focusZ, wind.x.toDouble(), wind.z.toDouble());
    if (w.told) wind = {Real::fromRatio(w.x, 65536), wind.y, Real::fromRatio(w.z, 65536)};
}
} // namespace nature_runtime_detail

terraweave::ForestWindState forestWindFromNature(const NaturePresentationFrame& frame, terraweave::ForestWindState base) {
    if (!frame.valid) return base;
    const WindPlace mean = nemi_fdg_field_wind(frame.meanWindX, frame.meanWindZ);
    base.xCmPerSec = mean.x;
    base.zCmPerSec = mean.z;
    base.gustPermille = std::uint32_t(mean.gust);
    terraweave::validateForestWind(base);
    return base;
}

std::shared_ptr<const terraweave::ForestWindField> forestWindFieldFromNature(const NaturePresentationFrame& frame, int nodes) {
    const WindLattice l = nemi_fdg_field_lattice(grid(frame), nodes, terraweave::kWorldLimitCm);
    if (!l.columns) return nullptr;
    auto field = std::make_shared<terraweave::ForestWindField>();
    field->originXcm = l.x;
    field->originZcm = l.z;
    field->spacingCm = std::int32_t(l.step);
    field->columns = std::uint32_t(l.columns);
    field->rows = std::uint32_t(l.rows);
    field->samples.resize(std::size_t(l.columns) * std::size_t(l.rows));
    nemi_fdg_field_winds(grid(frame), items(std::span(frame.cells)), frame.meanWindX, frame.meanWindZ, l.metres, l.columns, l.rows, items(std::span(field->samples)));
    field->validate();
    return field;
}
} // namespace nemi::world
