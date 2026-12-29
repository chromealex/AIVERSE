// The C++ side of climate_files.fdg and climate_edits.fdg: what a map says about PHYSIS, and edits of its fields.
#include "engine/fledge/Packet.h"
#include "engine/fledge/RulesDoc.h"
#include "engine/physis/PhysisFieldRuntime.h"
#include "engine/physis/PhysisProjectConfig.h"

#define CALL(name) pick<Real>(nemi_fdg_##name, nemi_fdg_##name##_float)
#define DOC(doc) doc.texts(), doc.spots(), doc.hears(), doc.tell()

namespace nemi::physis {
using namespace fledge::detail;
using In = fledge::Unpacked;

// In the order of climate_files.fdg.
template <class F> static void fields(WindZone& v, F&& f) {
    f(v.center, v.radiusMeters, v.velocity, v.gustAmplitude, v.seed, v.startTick, v.durationTicks, v.gustPeriodTicks);
}
template <class F> static void place(StormEvent& v, F&& f) {
    f(v.center, v.driftPerTick, v.eyeRadiusMeters, v.outerRadiusMeters, v.heightMeters, v.tangentialWind, v.radialInflow, v.updraft, v.precipitationBoost,
      v.pressureDrop, v.startTick, v.durationTicks);
}
template <class F> static void fields(StormEvent& v, F&& f) {
    place(v, f);
    f(v.kind, v.clockwise, v.enabled);
}
template <class F> static void fields(GravityField& v, F&& f) {
    f(v.mode, v.center, v.radiusMeters, v.acceleration, v.radialMagnitude, v.priority, v.overrideBaseline, v.enabled);
}
template <class F> static void fields(TornadoTrack& t, F&& f) {
    f(t.speedPerTick, t.heading, t.turnPerTick, t.boundsMin, t.boundsMax, t.damagePerTick, t.damageRadiusMeters, t.fireSuppression, t.fireFanning,
      t.debrisPerTick, t.debrisMassKg, t.debrisAreaSqMeters, t.maxDebris, t.debrisLifeTicks, t.rng, t.rampTicks, t.mode, t.loop, t.waypoints);
}
template <class F> static void fields(TornadoNature& n, F&& f) {
    f(n.waterThresholdMeters, n.waterDecayPerTick, n.recoverPerTick, n.spoutStrength, n.spoutLandDecayPerTick, n.intakePerTick, n.heatDecayPerTick,
      n.quenchPerTick, n.halfHeat, n.ignitePerTick, n.igniteStrength, n.emberPerTick, n.emberIgnite, n.heatDamagePerTick, n.scourPerTick,
      n.maxScourMeters, n.depositPerTick, n.soilCapacity, n.rng, n.maxEmbers, n.emberLifeTicks, n.kind, n.fire);
}
template <class F> static void fields(WeatherAir& a, F&& f) {
    f(a.kind, a.gravity, a.density, a.viscosity, a.soundSpeed, a.dropMillimetres, a.dropDensity, a.dropSkin, a.downpourMmPerHour, a.rainFloorMeters,
      a.dustWind, a.dropSpeed, a.flakeSpeed, a.naturalFog);
}
template <class F> static void fields(WeatherBank& b, F&& f) {
    f(b.kind, b.center, b.driftPerTick, b.radiusMeters, b.heightMeters, b.strength, b.cloudBaseMeters, b.strikesPerMinute, b.igniteChance, b.startTick,
      b.durationTicks, b.rampTicks, b.enabled);
}
template <class F> static void fields(AuthoredIgnition& g, F&& f) { f(g.center, g.radiusMeters, g.strength, g.tick); }
template <class F> static void fields(AuthoredTornado& a, F&& f) {
    f(a.id);
    place(a.storm, f);
    f(a.storm.clockwise, a.storm.enabled, a.track, a.nature);
}
template <class F> static void fields(AuthoredField& a, F&& f) {
    f(a.id, a.kind);
    if (a.kind == AuthoredFieldKind::Storm) a.data = StormEvent{};
    else if (a.kind == AuthoredFieldKind::Gravity) a.data = GravityField{};
    std::visit([&](auto& v) { f(v); }, a.data);
}
template <class F> static void fields(AuthoredWeather& w, F&& f) { f(w.air, w.banks); }
template <class F> static void fields(SnowpackConfig& c, F&& f) {
    f(c.snowfallMmPerHour, c.meltMmPerHourPerC, c.compactMmPerHour, c.driftMmPerHour, c.freshDensityPermille, c.packedDensityPermille, c.windStartMps, c.windFullMps);
}

namespace {
// The numbers that a reader gives; what is wrong in the document comes as an exception.
template <class Call> auto read(Call&& call) {
    fl_arr_long list{};
    if (call(&list) != 0) {
        const std::string what = nemi_fdg_error();
        if (what.starts_with("number '") || what.starts_with("integer '")) throw JsonError(what);
        if (what.starts_with("PHYSIS grid bounds") || what.starts_with("PHYSIS climate bounds") || what.starts_with("PHYSIS anchor bounds")) throw std::out_of_range(what);
        throw std::invalid_argument(what);
    }
    return list;
}
std::optional<AuthoredWeather> weatherIn(In& in) {
    if (!in.get<bool>()) return std::nullopt;
    return in.get<AuthoredWeather>();
}
} // namespace

bool validFieldName(const std::string& name) {
    const SmallMemory memory;
    return nemi_fdg_climate_name({const_cast<char*>(name.data()), std::int64_t(name.size())});
}

std::vector<AuthoredField> parseFieldAssets(const Json& physisBlock, const InstallOptions& options) {
    const ThreadMemory memory;
    const fledge::RulesDoc doc(physisBlock);
    bool on[3] = {options.enableWindZones, options.enableStorms, options.enableGravityFields};
    return In(read([&](auto* out) { return CALL(climate_fields)(DOC(doc), items(std::span(on)), out); })).get<std::vector<AuthoredField>>();
}

std::vector<AuthoredTornado> parseTornadoes(const Json& physisBlock, std::uint32_t ticksPerSecond) {
    const ThreadMemory memory;
    const fledge::RulesDoc doc(physisBlock);
    auto out = In(read([&](auto* list) { return CALL(climate_tornadoes)(DOC(doc), ticksPerSecond, list); })).get<std::vector<AuthoredTornado>>();
    for (auto& a : out) prepareTornado(a.storm, a.track);
    return out;
}

std::vector<AuthoredIgnition> parseIgnitions(const Json& physisBlock, std::uint32_t ticksPerSecond) {
    const ThreadMemory memory;
    const fledge::RulesDoc doc(physisBlock);
    return In(read([&](auto* out) { return CALL(climate_ignitions)(DOC(doc), ticksPerSecond, out); })).get<std::vector<AuthoredIgnition>>();
}

std::optional<AuthoredWeather> parseWeather(const Json& physisBlock, std::uint32_t ticksPerSecond) {
    const ThreadMemory memory;
    const fledge::RulesDoc doc(physisBlock);
    In in(read([&](auto* out) { return CALL(climate_weathers)(DOC(doc), ticksPerSecond, out); }));
    return weatherIn(in);
}

TornadoNature defaultTornadoNature(std::uint32_t ticksPerSecond) {
    const ThreadMemory memory;
    return In(CALL(tornado_nature)(ticksPerSecond)).get<TornadoNature>();
}

std::optional<InstallOptions> optionsFromMap(const Json& map) {
    const ThreadMemory memory;
    const fledge::RulesDoc doc(map);
    In in(read([&](auto* out) { return CALL(climate_file)(DOC(doc), out); }));
    if (!in.get<bool>()) return std::nullopt;
    InstallOptions o;
    auto& c = o.climate;
    in(c.originX, c.originZ, c.width, c.height, c.cellSizeMeters, c.seed, c.baseTemperature, c.baseHumidity);
    in(o.enableDisasters, o.enableWindZones, o.enableGravityFields, o.enableForces, o.enableSnowpack);
    if (o.enableSnowpack) in(o.snowpack);
    in(o.enableStorms, o.enableTornadoes);
    (void)in.get<std::int64_t>();
    if (const auto weather = weatherIn(in)) {
        o.enableWeather = true;
        o.weatherAir = weather->air;
    }
    auto& d = o.disasters;
    in(d.fireSpreadRate, d.fireGrowthRate, d.fuelConsumptionRate, d.rainSuppressionRate, d.wetnessSuppressionRate, o.scourCellMeters, o.streamingChunkCells);
    std::vector<std::array<Real, 3>> anchors;
    in(anchors);
    for (const auto& a : anchors) o.anchors.push_back({{a[0], Real{}, a[1]}, a[2]});
    in(o.workerThreads, o.externalSnowIce, o.floodMode);
    return o;
}

// ---- Edits ---------------------------------------------------------------------------------------

namespace {
fl_str str(const std::string& s) { return {const_cast<char*>(s.data()), std::int64_t(s.size())}; }
struct Revisions {
    std::vector<fl_str> ids, contents;
    std::vector<std::int32_t> kinds;
    explicit Revisions(std::vector<FieldRevision>& list) {
        std::sort(list.begin(), list.end(), [](const auto& a, const auto& b) { return a.id < b.id; });
        for (std::size_t i = 0; i < list.size(); ++i) {
            if (list[i].id.empty()) throw std::invalid_argument("PHYSIS field revision has empty ID");
            if (i && list[i - 1].id == list[i].id) throw std::invalid_argument("PHYSIS duplicate field revision ID");
            ids.push_back(str(list[i].id));
            contents.push_back(str(list[i].canonicalJson));
            kinds.push_back(std::int32_t(list[i].kind));
        }
    }
};
fl_arr_str all(std::vector<fl_str>& list) { return {list.data(), std::int64_t(list.size())}; }
} // namespace

bool validRuntimeField(const AuthoredField& field) {
    if (std::size_t(field.kind) != field.data.index()) return false;
    fledge::Packed numbers;
    std::visit([&](const auto& v) { numbers(v); }, field.data);
    const SmallMemory memory;
    return CALL(climate_field_sound)(str(field.id), std::int32_t(field.kind), items(std::span(numbers.n)));
}

std::vector<FieldChange> planFieldChanges(std::vector<FieldRevision> before, std::vector<FieldRevision> after) {
    Revisions old(before), now(after);
    const ThreadMemory memory;
    const auto steps = nemi_fdg_climate_plan(all(old.ids), items(std::span(old.kinds)), all(old.contents), all(now.ids), items(std::span(now.kinds)), all(now.contents));
    std::vector<FieldChange> out;
    for (std::int64_t i = 0; i < steps.len; i += 2) {
        const auto what = FieldChangeKind(steps.ptr[i]);
        auto& from = (what == FieldChangeKind::Remove ? before : after)[std::size_t(steps.ptr[i + 1])];
        out.push_back({what, from.id, from.kind});
    }
    return out;
}

} // namespace nemi::physis
