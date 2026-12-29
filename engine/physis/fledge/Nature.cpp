// The C++ side of climate_grid, climate_chunks, climate_drift, climate_picture and nature_touch (.fdg).
#include "engine/core/Columns.h"
#include "engine/physis/PhysisFractureOutbox.h"
#include "engine/physis/PhysisSceneGeometry.h"
#include "engine/physis/PhysisStreaming.h"
#include <memory>
#include <numeric>

#define NEMI_SAME(Cpp, Fdg, a, b, c, d) \
    static_assert(sizeof(Cpp) == sizeof(Fdg) && offsetof(Cpp, a) == offsetof(Fdg, b) && offsetof(Cpp, c) == offsetof(Fdg, d))
#define CALL(name) pick<Real>(nemi_fdg_##name, nemi_fdg_##name##_float)

namespace nemi::physis {
using namespace fledge::detail;
using fledge::owners;
using fledge::slots;
namespace {
NEMI_SAME(Cell, ::ClimateCell, z, z, elevation, height);
NEMI_SAME(Atmosphere, ::ClimateAir, wind, wind_x, snow, snow);
NEMI_SAME(Surface, ::ClimateGround, snowpack, snow, ice, ice);
NEMI_SAME(SurfaceMaterial, ::ClimateMatter, permeability, lets_through, tractionDry, grip);
NEMI_SAME(HazardCell, ::ClimateHazard, fire, fire, quake, quake);
NEMI_SAME(NatureProbeComponent, ::NatureProbe, position, x, enabled, on);
NEMI_SAME(NatureContactComponent, ::NatureContact, quake, quake, valid, valid);
NEMI_SAME(ForceReceiver, ::NatureBody, massKg, mass, enabled, on);
NEMI_SAME(ForceOutput, ::NatureForce, sampledTick, tick, valid, valid);
NEMI_SAME(NatureStressReceiverComponent, ::NatureFibre, catastrophicLoadRatio, snaps, enabled, on);
NEMI_SAME(NatureStressOutputComponent, ::NatureStrain, sampledClimateTick, tick, valid, valid);
NEMI_SAME(NatureFractureOutboxComponent, ::NatureNews, aerodynamicForceN, push_x, delivery, state);
NEMI_SAME(ActivityAnchor, ::ClimateAnchor, position, x, radiusMeters, radius);
NEMI_SAME(StormEvent, ::ClimateStorm, startTick, start, enabled, on);
NEMI_SAME(WeatherFront, ::ClimateFront, velocity, speed_x, precipitationBoost, rain);
NEMI_SAME(SceneDiagnosticTile, ::ClimateTile, corners, x0, color, red);

// A component of a World that may be a snapshot: that one lends no arrays, so it is copied.
template <class T> struct Lent {
    std::unique_ptr<IPool> own;
    const Pool<T>* pool;
    explicit Lent(const World& world) : pool(world.readPool<T>()) {
        if (!pool || !pool->packed()) return;
        own = pool->clone();
        pool = static_cast<const Pool<T>*>(own.get());
    }
};
struct LentGrid {
    Lent<Cell> cell;
    Lent<Atmosphere> air;
    Lent<Surface> ground;
    Lent<SurfaceMaterial> matter;
    Lent<HazardCell> hazard;
    explicit LentGrid(const World& world) : cell(world), air(world), ground(world), matter(world), hazard(world) {}
};
template <class T> Items rows(const Pool<T>* pool) { return items(pool ? pool->values() : std::span<const T>()); }
#define COLUMN(pool) slots(pool), owners(pool), rows(pool)
#define GRID(world, state, g)                                                                                                     \
    gridOf(state.settings), fledge::entities(state.cells), view(world.generations()), fledge::flags(world.livingFlags()),          \
        COLUMN(g.cell.pool), COLUMN(g.air.pool), COLUMN(g.ground.pool), COLUMN(g.matter.pool), COLUMN(g.hazard.pool)

::ClimateGrid gridOf(const Settings& s) { return {s.originX, s.originZ, s.width, s.height, s.cellSizeMeters}; }
Items numbers(std::span<const Vec3> places) { return items(physisNumbers(places.data(), places.size())); }
Items numbers(std::span<Vec3> places) { return items(physisNumbers(places.data(), places.size())); }

const State& stateOf(const World& world) {
    const auto* state = world.resourceConst<State>();
    if (!state) throw std::logic_error("PHYSIS not initialized");
    return *state;
}
// Every row of a component is about to change.
template <class T> Pool<T>* column(World& world) {
    auto* pool = world.writeColumn<T>();
    if (!pool || pool->size() == 0) return nullptr;
    std::vector<std::int32_t> all(pool->size());
    std::iota(all.begin(), all.end(), 0);
    world.columnTouched<T>(all);
    return pool;
}
::ClimateView viewOf(const DiagnosticRequest& r) { return {r.originX, r.originZ, r.width, r.height, r.stride, std::int32_t(r.layer)}; }
} // namespace

void respond(EnvironmentalResponse& response, const Sample& cell, Real permeability, Real tractionDry) {
    const SmallMemory memory;
    std::array<Real, 3> out{};
    CALL(climate_response)(items(std::span(out)), std::bit_cast<::ClimateAir>(cell.atmosphere), std::bit_cast<::ClimateGround>(cell.surface),
                           std::bit_cast<std::int64_t>(permeability), std::bit_cast<std::int64_t>(tractionDry));
    response.tractionMultiplier = out[0];
    response.runoffPotential = out[1];
    response.fireSuppression = out[2];
}

void moveFronts(World& world) {
    if (auto* fronts = column<WeatherFront>(world)) {
        const SmallMemory memory;
        CALL(climate_fronts)(items(fronts->values()));
    }
}
void advanceStormTracks(World& world, std::uint64_t processedTick) {
    if (auto* storms = column<StormEvent>(world)) {
        const SmallMemory memory;
        CALL(climate_storms)(items(storms->values()), processedTick);
    }
}

// ---- Streaming -------------------------------------------------------------------------------

void updateActiveChunks(World& world) {
    const World& read = world;
    const auto* state = read.resourceConst<State>();
    const auto* current = read.resourceConst<ActiveChunks>();
    if (!state || !current) return;
    ActiveChunks next = *current;
    const auto* anchors = world.readColumn<ActivityAnchor>();
    {
        const SmallMemory memory;
        CALL(climate_wake)(items(std::span(next.active)), next.chunksX, next.chunkCells, gridOf(state->settings), rows(anchors));
    }
    next.all = !anchors || anchors->size() == 0;
    if (next.all == current->all && next.active == current->active) return;
    ++next.revision;
    world.setResource<ActiveChunks>(next);
}

std::size_t activeCellCount(const World& world) {
    const auto* state = world.resourceConst<State>();
    if (!state) return 0;
    const auto* mask = world.resourceConst<ActiveChunks>();
    if (!mask || mask->all || state->settings.width <= 0 || mask->chunkCells <= 0) return state->cells.size();
    const SmallMemory memory;
    return std::size_t(nemi_fdg_climate_awake_cells(items(std::span(mask->active)), mask->chunksX, mask->chunkCells, state->settings.width, std::int32_t(state->cells.size())));
}

// ---- What nature does to an entity -------------------------------------------------------------

void advanceNatureContacts(World& world, std::uint32_t simulationTick) {
    auto* contacts = column<NatureContactComponent>(world);
    if (!contacts) return;
    const World& read = world;
    const auto* state = read.resourceConst<State>();
    static const State none;
    if (!state) state = &none;
    const auto* probes = world.readColumn<NatureProbeComponent>();
    std::vector<std::int32_t> asked(contacts->size());
    std::vector<Vec3> places(contacts->size());
    const ThreadMemory memory;
    std::size_t many = 0;
    if (state != &none)
        many = std::size_t(CALL(nature_asked)(owners(contacts), COLUMN(probes), items(std::span(asked)), numbers(std::span(places))));
    asked.resize(many);
    places.resize(many);
    std::vector<Vec3> winds(many), pulls(many);
    if (many) {
        windsWithStorms(read, windRows(read), places, winds);
        fledge::gravityAt<Real>(gravityRows(read).view(), places, pulls);
    }
    const LentGrid grid(read);
    CALL(nature_feel)(items(contacts->values()), GRID(read, (*state), grid), items(std::span(asked)), numbers(std::span(places)),
                      numbers(std::span(winds)), numbers(std::span(pulls)), state->tick, simulationTick);
}

bool validNatureStressReceiver(const NatureStressReceiverComponent& v) {
    const SmallMemory memory;
    ::NatureFibre fibre;
    std::memcpy(&fibre, &v, sizeof fibre);
    return CALL(nature_fibre_sound)(fibre);
}

void advanceNatureStress(World& world) {
    const auto tick = stateOf(world).tick;
    auto* strains = column<NatureStressOutputComponent>(world);
    if (!strains) return;
    const auto* fibres = world.readColumn<NatureStressReceiverComponent>();
    const auto* forces = world.readColumn<ForceOutput>();
    const auto* bodies = world.readColumn<ForceReceiver>();
    const auto* contacts = world.readColumn<NatureContactComponent>();
    const auto* probes = world.readColumn<NatureProbeComponent>();
    const SmallMemory memory;
    CALL(nature_strain)(owners(strains), items(strains->values()), COLUMN(fibres), COLUMN(forces), COLUMN(bodies), COLUMN(contacts), COLUMN(probes), tick);
}

// ---- What broke --------------------------------------------------------------------------------

static ::NatureNews newsOf(const NatureFractureOutboxComponent& v) {
    ::NatureNews out;
    std::memcpy(&out, &v, sizeof out);
    return out;
}

std::uint64_t natureFractureEventKey(Entity entity, std::uint64_t climateTick) { return nemi_fdg_nature_news_key(fledge::entity(entity), climateTick); }

void advanceNatureFractureOutbox(World& world) {
    const auto tick = stateOf(world).tick;
    auto* news = column<NatureFractureOutboxComponent>(world);
    if (!news) return;
    const auto* strains = world.readColumn<NatureStressOutputComponent>();
    const SmallMemory memory;
    nemi_fdg_nature_report(owners(news), items(news->values()), COLUMN(strains), tick);
}

std::vector<NatureFractureEvent> pendingNatureFractures(const World& world) {
    const Lent<NatureFractureOutboxComponent> news(world);
    std::vector<NatureFractureEvent> events;
    if (!news.pool || news.pool->size() == 0) return events;
    std::vector<std::int32_t> waiting(news.pool->size());
    const ThreadMemory memory;
    waiting.resize(std::size_t(nemi_fdg_nature_waiting(owners(news.pool), rows(news.pool), items(std::span(waiting)))));
    events.reserve(waiting.size());
    for (const auto row : waiting) {
        const auto& out = news.pool->values()[std::size_t(row)];
        events.push_back({news.pool->owners()[std::size_t(row)], out.eventKey, out.climateTick, out.aerodynamicForceN, out.bendingMomentNm, out.accumulatedDamage});
    }
    return events;
}

bool acknowledgeNatureFracture(World& world, Entity entity, std::uint64_t eventKey, std::uint64_t climateTick) {
    const auto* prior = static_cast<const World&>(world).tryGetConst<NatureFractureOutboxComponent>(entity);
    if (!prior || !nemi_fdg_nature_told(newsOf(*prior), eventKey, climateTick)) return false;
    world.get<NatureFractureOutboxComponent>(entity).delivery = NatureFractureDelivery::Acknowledged;
    return true;
}

bool rearmNatureFractureAfterRepair(World& world, Entity entity, std::uint64_t acknowledgedKey, std::uint64_t acknowledgedTick) {
    const World& read = world;
    const auto* climate = read.resourceConst<State>();
    const auto* outbox = read.tryGetConst<NatureFractureOutboxComponent>(entity);
    const auto* stress = read.tryGetConst<NatureStressOutputComponent>(entity);
    if (!climate || !outbox || !stress) return false;
    ::NatureStrain strain;
    std::memcpy(&strain, stress, sizeof strain);
    if (!CALL(nature_ready_again)(newsOf(*outbox), strain, acknowledgedKey, acknowledgedTick, climate->tick)) return false;
    auto& writable = world.get<NatureFractureOutboxComponent>(entity);
    writable = {writable.eventKey, writable.climateTick};
    return true;
}

// ---- Pictures of the weather -------------------------------------------------------------------

std::uint16_t diagnosticNormalized(const DiagnosticRaster& raster, std::size_t index) {
    if (index >= raster.rawValues.size() || index >= raster.valid.size() || !raster.valid[index]) return 0;
    return std::uint16_t(nemi_fdg_climate_share(raster.rawValues[index], raster.minRaw, raster.maxRaw));
}

std::uint8_t blendDebugChannel(std::uint8_t start, std::uint8_t end, std::uint16_t t) { return std::uint8_t(nemi_fdg_climate_blend(start, end, t)); }

DebugColor debugColor(std::uint16_t normalized, DebugPalette palette) {
    const auto c = std::uint32_t(nemi_fdg_climate_colour(normalized, std::int32_t(palette)));
    return {std::uint8_t(c), std::uint8_t(c >> 8), std::uint8_t(c >> 16), std::uint8_t(c >> 24)};
}

Real diagnosticValue(const NatureFieldSample& sample, DiagnosticLayer layer) {
    const auto& e = sample.environment;
    switch (layer) {
        case DiagnosticLayer::TemperatureCelsius: return e.temperature;
        case DiagnosticLayer::RelativeHumidity: return e.humidity;
        case DiagnosticLayer::PressureHpa: return sample.pressureHpa;
        case DiagnosticLayer::Rain: return e.rain;
        case DiagnosticLayer::Snow: return e.snow;
        case DiagnosticLayer::SurfaceWetness: return e.wetness;
        case DiagnosticLayer::SnowpackMeters: return e.snowpack;
        case DiagnosticLayer::SurfaceIce: return e.ice;
        case DiagnosticLayer::Fire: return sample.hazards.fire;
        case DiagnosticLayer::Quake: return sample.hazards.quake;
        case DiagnosticLayer::LocalFloodMeters: return sample.hazards.waterDepth;
        default: break;
    }
    if (!diagnosticNeeds3DField(layer)) return {};
    const Vec3 field = layer == DiagnosticLayer::GravityMagnitude ? sample.gravityAcceleration : sample.windVelocity;
    const SmallMemory memory;
    return std::bit_cast<Real>(CALL(climate_in_space)(std::int32_t(layer), numbers(std::span(&field, 1))));
}

bool sampleDiagnosticRasterWithField(const World& world, const DiagnosticRequest& request, DiagnosticRaster& output, const DiagnosticField& field) {
    const auto* state = world.resourceConst<State>();
    const auto shape = viewOf(request);
    if (!state || !nemi_fdg_climate_view_sound(shape)) return false;
    DiagnosticRaster next;
    next.originX = request.originX;
    next.originZ = request.originZ;
    next.width = std::int32_t((std::int64_t(request.width) + request.stride - 1) / request.stride);
    next.height = std::int32_t((std::int64_t(request.height) + request.stride - 1) / request.stride);
    next.stride = request.stride;
    next.layer = request.layer;
    next.tick = state->tick;
    const auto count = std::size_t(next.width) * std::size_t(next.height);
    next.rawValues.resize(count);
    next.valid.resize(count);
    const bool space = diagnosticNeeds3DField(request.layer);
    std::vector<std::int32_t> points(space ? count : 0);
    std::vector<Vec3> places(space ? count : 0);
    const LentGrid grid(world);
    const ThreadMemory memory;
    const auto many = std::size_t(CALL(climate_look)(shape, GRID(world, (*state), grid), items(std::span(next.rawValues)), items(std::span(next.valid)),
                                                     items(std::span(points)), numbers(std::span(places))));
    if (many) {
        points.resize(many);
        places.resize(many);
        std::vector<Vec3> found(many);
        field(request.layer, places, found);
        CALL(climate_look_in_space)(shape.layer, items(std::span(next.rawValues)), items(std::span(next.valid)), items(std::span(points)), numbers(std::span(found)));
    }
    const auto range = nemi_fdg_climate_range(items(std::span(next.rawValues)), items(std::span(next.valid)));
    next.minRaw = range.low;
    next.maxRaw = range.high;
    next.sampleCount = std::uint32_t(range.count);
    output = std::move(next);
    return true;
}

bool sampleDiagnosticRaster(const World& world, const DiagnosticRequest& request, DiagnosticRaster& output) {
    return sampleDiagnosticRasterWithField(world, request, output, [&](DiagnosticLayer layer, std::span<const Vec3> places, std::span<Vec3> out) {
        if (layer == DiagnosticLayer::GravityMagnitude) fledge::gravityAt<Real>(gravityRows(world).view(), places, out);
        else windsWithStorms(world, windRows(world), places, out);
    });
}

bool sampleDiagnosticRasterIndexed(const FieldSpatialIndex& index, const DiagnosticRequest& request, DiagnosticRaster& output) {
    return sampleDiagnosticRasterWithField(index.world(), request, output, [&](DiagnosticLayer layer, std::span<const Vec3> places, std::span<Vec3> out) {
        for (std::size_t i = 0; i < places.size(); ++i)
            out[i] = layer == DiagnosticLayer::GravityMagnitude ? index.gravityAt(places[i]) : index.windWithStormsAt(places[i]);
    });
}

std::vector<SceneDiagnosticTile> makeSceneDiagnosticTiles(const World& world, const DiagnosticRaster& raster, DebugPalette palette, Real lift) {
    std::vector<SceneDiagnosticTile> tiles;
    const auto* state = world.resourceConst<State>();
    if (!state || raster.width <= 0 || raster.height <= 0 || raster.stride <= 0 || raster.width > 256 || raster.height > 256 ||
        raster.rawValues.size() != raster.valid.size() || raster.rawValues.size() != std::size_t(raster.width) * std::size_t(raster.height))
        return tiles;
    tiles.resize(raster.rawValues.size());
    const LentGrid grid(world);
    const ThreadMemory memory;
    const ::ClimateView shape{raster.originX, raster.originZ, raster.width, raster.height, raster.stride, std::int32_t(raster.layer)};
    const ::ClimateRange range{raster.minRaw, raster.maxRaw, std::int32_t(raster.sampleCount)};
    tiles.resize(std::size_t(CALL(climate_tiles)(shape, range, raster.width, GRID(world, (*state), grid), items(std::span(raster.rawValues)),
                                                 items(std::span(raster.valid)), std::int32_t(palette), value(lift), items(std::span(tiles)))));
    return tiles;
}

} // namespace nemi::physis
