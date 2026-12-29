// The host side of the operations liqua_* (apps/editor/fledge/liqua_ops.fdg): the volumes of the open map through the parser of the engine, and
// runs without a game, which are deterministic.
#include "LiquaOps.h"
#include "SoundGenOps.h"
#include "Workspace.h"
#include "engine/fluid/LiquaData.h"
#include "engine/fluid/LiquaLattice.h"
#include "engine/fluid/LiquaFlip.h"
#include "engine/world/NereidWaterManifest.h"
#include <stdexcept>

namespace nemi::editor {
namespace {
using namespace nemi::fluid;

Json str(std::string s) { return Json::string(std::move(s)); }
Json count(uint64_t n) { return Json::number(int64_t(n)); }
Json list(std::initializer_list<double> values) {
    Json a = Json::array();
    for (double v : values) a.push(exactNumber(v));
    return a;
}
template <class V> Json vec(const V& v) { return list({v.x.toDouble(), v.y.toDouble(), v.z.toDouble()}); }
const char* solverOf(const LiquaVolumeDesc& d) { return d.apic ? "apic" : d.flip ? "flip" : "pbf"; }

std::vector<LiquaVolumeDesc> volumesOf(const Json& section) {
    std::vector<LiquaVolumeDesc> vols;
    std::string err;
    if (!liquaParseSection(section, vols, err)) throw std::runtime_error("map liqua section: " + err);
    return vols;
}

LiquaVolumeDesc volumeOf(const Json& volume, const std::string& who) {
    LiquaVolumeDesc d;
    std::string err;
    if (!liquaParseVolume(volume, d, err)) throw std::runtime_error(who + ": " + err);
    return d;
}

lib::nereid::WaterBodyComponent floodBody(const Workspace& ws, const LiquaFloodScene& flood) {
    if (!ws.map.data.extra["nereidWater"]["surfaces"].isArray()) throw std::runtime_error("flood.surfaceId: missing NEREID surfaces");
    Json root = Json::object();
    root.set("nereidWater",ws.map.data.extra["nereidWater"]);
    for (const auto& surface : world::parseNereidWaterManifest(root).surfaces)
        if (surface.id==flood.surfaceId && lib::nereid::validWaterBody(surface.body)) return surface.body;
    throw std::runtime_error("flood.surfaceId: missing or disabled NEREID body");
}

Json facts(const LiquaVolumeDesc& d) {
    Json j = Json::object();
    j.set("id", str(d.id));
    j.set("solver", str(solverOf(d)));
    Json mats = Json::array();
    for (uint32_t i = 0; i < d.materialCount; ++i) mats.push(str(d.presets[i].empty() ? "water" : d.presets[i]));
    j.set("materials", std::move(mats));
    const auto& p = d.params;
    j.set("lo", vec(p.boxLo));
    j.set("hi", vec(p.boxHi));
    j.set("fills", count(d.fills.size()));
    j.set("emitters", count(d.emitters.size()));
    j.set("drains", count(d.drains.size()));
    j.set("nereid", Json::fromBool(d.nereid));
    j.set("terrain", Json::fromBool(d.terrain));
    if (d.flood) {
        j.set("floodSurfaceId", count(d.flood->surfaceId));
        j.set("floodPorts", count(d.flood->links.size()));
    }
    j.set("walls", Json::fromBool(d.renderWalls));
    j.set("surface", str(d.renderMesh ? "mesh" : "splats"));
    j.set("bounds", str(p.open ? "open" : "box"));
    if (p.open && d.limitAuthored) {
        j.set("limitLo", vec(p.limitLo));
        j.set("limitHi", vec(p.limitHi));
    }
    j.set("resolution", str(d.renderResolution == 1 ? "full" : d.renderResolution == 2 ? "half" : "auto"));
    if (d.zone) {   // particles only around a point; "camera": view-only in the game
        Json z = Json::object();
        z.set("radius", exactNumber(d.zoneDesc.radius.toDouble()));
        z.set("depth", exactNumber(d.zoneDesc.depth.toDouble()));
        z.set("follow", str(d.zoneCamera ? "camera" : "fixed"));
        if (d.zoneDesc.hasLevel) z.set("level", exactNumber(d.zoneDesc.level.toDouble()));
        j.set("zone", std::move(z));
    }
    LiquaVolume vol;
    if (liquaBuildVolume(d, vol)) j.set("particles", count(vol.solver.size()));
    return j;
}

Json told(const LiquaVolumeDesc& d) {
    Json j = Json::object();
    j.set("volume", liquaVolumeJson(d));
    j.set("facts", facts(d));
    return j;
}

Json read(const Json& section) {
    Json out = Json::array();
    for (const auto& v : volumesOf(section)) out.push(told(v));
    return out;
}

Json volume(const Json& with) {
    const std::string who = with.getStr("who");
    const auto d = volumeOf(with["volume"], who);
    LiquaVolume probe;
    if (!liquaBuildVolume(d, probe)) throw std::runtime_error(who + ": the solver refuses these parameters");
    return told(d);
}

// Volumes that the map is to get, together.
Json check(const Workspace& ws, const Json& volumes) {
    std::vector<LiquaVolumeDesc> all;
    for (const auto& v : volumes.items()) all.push_back(volumeOf(v, "liqua"));
    std::string err;
    if (!liquaValidateVolumes(all, err)) throw std::runtime_error("liqua: " + err);
    for (const auto& v : all) if (v.flood) (void)floodBody(ws,*v.flood);
    return Json::fromBool(true);
}

Json presets() {
    Json out = Json::array();
    for (uint32_t i = 0; i <= uint32_t(LiquaPreset::Lava); ++i) {
        const auto preset = LiquaPreset(i);
        const auto m = liquaPreset<Real>(preset);
        Json e = Json::object();
        e.set("preset", str(liquaPresetName(preset)));
        e.set("viscosity", Json::number(m.viscosity));
        e.set("viscosityCold", Json::number(m.viscosityCold));
        e.set("hotTemp", Json::number(m.hotTemp));
        e.set("coldTemp", Json::number(m.coldTemp));
        e.set("cohesion", Json::number(m.cohesion));
        e.set("coolRate", Json::number(m.coolRate));
        e.set("diffusion", Json::number(m.diffusion));
        e.set("solidTemp", Json::number(m.solidTemp));
        e.set("yieldSpeed", Json::number(m.yieldSpeed));
        e.set("solidifies", Json::fromBool(m.solidifies));
        out.push(std::move(e));
    }
    return out;
}

Json lattice(const Json& with) {
    LatticeSize size{};
    for (size_t i = 0; i < 3; ++i) size[i] = uint32_t(with["size"][i].integer());
    LiquaLattice g;
    if (!latticeInit(g, size, with.has("omega") ? with["omega"].fx() : Real::fromInt(1)))
        throw std::runtime_error("liqua_preview: lattice.omega must be in (0,1]");
    for (const auto& cell : with["solid"].items()) g.solid[size_t(cell.integer())] = 1;
    const auto source = uint32_t(with.getInt("source")), probe = uint32_t(with.getInt("probe"));
    if (!latticeSeed(g, source, with.has("density") ? with["density"].fx() : Real::fromRatio(11, 10)) || g.solid[probe])
        throw std::runtime_error("liqua_preview: lattice.source and probe must be fluid, density in [0.5,1.5]");
    if (with.has("smoke") && !latticeSeedSmoke(g, source, with["smoke"].fx()))
        throw std::runtime_error("liqua_preview: lattice.smoke must be in [0,1]");
    const uint32_t n = latticeCells(size), steps = uint32_t(with.getInt("steps"));
    std::vector<LatticeCell<Real>> scratch;
    std::vector<Real> tracer;
    for (uint32_t tick = 0; tick < steps; ++tick) latticeStep(g,scratch,&tracer);
    const auto sample = latticeMoments(g.cells[probe]);
    const auto v = sample.velocity();
    Real mass{};
    Hasher hash;
    for (auto extent : g.size) hash.u32(extent);
    hash.fx(g.omega);
    for (uint32_t i = 0; i < n; ++i) {
        hash.u32(g.solid[i]);
        for (Real pop : g.cells[i]) {
            if (!g.solid[i]) mass += pop;
            hash.fx(pop);
        }
    }
    Json r = Json::object();
    if (!g.smoke.empty()) {
        Real total{};
        for (auto m : g.smoke) { total += m; hash.fx(m); }
        r.set("smoke", Json::number(g.smoke[probe]));
        r.set("smokeMass", Json::number(total));
    }
    r.set("steps", count(steps));
    r.set("cells", count(n));
    r.set("mass", Json::number(mass));
    r.set("density", Json::number(sample.density));
    r.set("velocity", vec(v));
    r.set("hash", str(std::to_string(hash.value())));
    return r;
}

LiquaVolumeDesc asked(const Json& with) {
    if (with.has("volume")) return volumeOf(with["volume"], "liqua_preview");
    const std::string id = with.getStr("id");
    std::optional<LiquaVolumeDesc> found;
    for (auto& v : volumesOf(with["section"])) if (v.id == id) found = std::move(v);
    if (!found) throw std::runtime_error("liqua_preview: no volume '" + id + "'");
    return *found;
}

Json run(const Workspace& ws, const Json& with) {
    LiquaVolumeDesc d = asked(with);
    const std::string solver = with.getStr("solver", solverOf(d));
    const int ticks = int(with.getInt("ticks"));
    d.apic = solver == "apic";
    d.flip = d.apic || solver == "flip";
    LiquaRunStats st;
    std::optional<World> preview;
    uint32_t taken = 0, released = 0;
    uint64_t moved = 0;
    std::function<void(LiquaSolver&,uint32_t)> transfer;
    if (d.flood) {
        if (d.flood->grid.cells.size()*size_t(ticks)>1048576)
            throw std::runtime_error("liqua_preview: flood exceeds 1048576 cell updates");
        const auto body = preview.emplace().create();
        preview->add<lib::nereid::WaterBodyComponent>(body,floodBody(ws,*d.flood));
        d.flood->grid = d.flood->bind(body);
        transfer = [&](LiquaSolver& s, uint32_t tick) {
            for (auto& link : d.flood->links) {
                auto& count = link.release ? released : taken;
                count += exchangeLiquaFlood(s,link,d.flood->grid);
            }
            moved += lib::nereid::stepNereidFlood(d.flood->grid,tick,17).movedCm;
        };
    }
    if (d.flip) {
        if (d.params.open || d.terrain || d.materialCount != 1 || ticks < 1 || ticks > 60)
            throw std::runtime_error("liqua_preview: flip/apic requires a closed water box, 1..60 ticks");
        FlipWork<Real> work;
        uint32_t budget = 262144;
        st = liquaRunWith(d,ticks,[&](LiquaSolver& s) {
            FlipGrid grid;
            if (!flipGrid(s,grid) || grid.count > budget || !flipStep(s,work))
                throw std::runtime_error("liqua_preview: flip/apic requires bounded water aligned to h within 262144 cell steps");
            budget -= grid.count;
        },transfer);
        if (!st.steps) throw std::runtime_error("liqua_preview: invalid flip volume");
    } else st = liquaRunWith(d,ticks,[](LiquaSolver& s){ s.step(); },transfer);
    Json r = Json::object();
    if (d.flood) {
        uint64_t water = 0, carry = 0;
        for (const auto& cell : d.flood->grid.cells) water += cell.volumeCm;
        for (const auto& link : d.flood->links) carry += link.carryMm3;
        Json flood = Json::object();
        flood.set("taken",Json::number(int64_t(taken)));
        flood.set("released",Json::number(int64_t(released)));
        flood.set("movedCm",Json::number(int64_t(moved)));
        flood.set("waterCm",Json::number(int64_t(water)));
        flood.set("externalCm",Json::number(int64_t(d.flood->grid.externalVolumeCm)));
        flood.set("carryMm3",Json::number(int64_t(carry)));
        r.set("flood",std::move(flood));
    }
    r.set("solver", str(solver));
    r.set("surface", str(d.renderMesh ? "mesh" : "splats"));
    r.set("id", str(d.id));
    r.set("steps", count(uint64_t(st.steps)));
    r.set("particles", count(st.particles));
    r.set("emitted", count(st.emitted));
    r.set("drained", count(st.drained));
    r.set("lost", count(st.lost));
    if (d.zone) {   // headless: the zone's level is its water (no map NEREID bodies)
        r.set("zoneSpawned", count(st.zoneSpawned));
        r.set("zoneReturned", count(st.zoneReturned));
    }
    r.set("frozen", count(st.frozen));
    r.set("meanY", exactNumber(st.meanY));
    r.set("maxY", exactNumber(st.maxY));
    r.set("extentX", list({st.minX, st.maxX}));
    r.set("extentZ", list({st.minZ, st.maxZ}));
    r.set("maxSpeed", exactNumber(st.maxSpeed));
    r.set("meanTemp", exactNumber(st.meanTemp));
    r.set("hash", str(std::to_string(st.hash)));
    return r;
}

} // namespace

std::optional<Json> liquaAnswer(const Workspace& ws, const std::string& what, const Json& with) {
    if (what == "liqua.presets") return presets();
    if (what == "liqua.read") return read(with);
    if (what == "liqua.volume") return volume(with);
    if (what == "liqua.check") return check(ws, with);
    if (what == "liqua.lattice") return lattice(with);
    if (what == "liqua.run") return run(ws, with);
    return {};
}

} // namespace nemi::editor
