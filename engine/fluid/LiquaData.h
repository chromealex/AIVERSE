#pragma once
#include <stdexcept>
// LIQUA scene data: the "liqua" section of a map / scene JSON, its validation, the round trip back to JSON (Studio,
// MCP) and spawning of the ECS entities (volume, emitters, drains, NEREID hand-over). Numbers are read from their
// JSON literals into Real (exact decimal parsing in the deterministic mode), never through a platform float.
//
//   "liqua": { "volumes": [ {
//       "id": "pool",                                  // unique, [A-Za-z0-9_-], up to 48 chars
//       "box": { "lo": [0,0,0], "hi": [1,1,0.5] },     // container, metres
//       "h": 0.1, "spacing": 0.5, "substeps": 2, "iterations": 3,
//       "gravity": [0,-9.81,0], "ambient": 20, "density": 1000,
//       "materials": [ { "preset": "water" }, { "preset": "lava", "coolRate": 0.3 } ],   // up to 8
//       "fills":    [ { "lo": [...], "hi": [...], "material": 0, "temperature": 20 } ],
//       "emitters": [ { "position": [...], "velocity": [...], "radius": 0.05, "material": 1, "temperature": 20 } ],
//       "drains":   [ { "lo": [...], "hi": [...] } ],
//       "nereid": true,                                // hand liquid over to NEREID water bodies
//       "terrain": true,                               // the map's ground is a boundary (game hosts, liquaHeightSdf)
//       "bounds": "open",                              // "box" (default): container walls; "open": no walls, the
//       "limit": { "lo": [...], "hi": [...] },         //   liquid flows anywhere inside the limit (default: the map)
//       "zone": { "radius": 4, "depth": 2, "margin": 0.5,  // open only: particles only in a cylinder (LiquaZone.h)
//                 "center": [x, z], "level": 1.2,      //   around center (or the camera: "follow": "camera"),
//                 "follow": "fixed" },                 //   filled from the NEREID water there (else from level)
//       "render":   { "radius": 0.03, "resolution": "auto", "walls": true }   // presentation only (LiquaRenderer)
//   } ] }
#include "LiquaEcs.h"
#include "LiquaFloodScene.h"
#include "LiquaNereid.h"
#include "LiquaZone.h"
#include "engine/data/Json.h"
#include "engine/data/fledge/RuleRows.h"
#include <algorithm>
#include <cmath>
#include <string>
#include <type_traits>
#include <vector>

namespace nemi::fluid {

inline constexpr size_t kLiquaMaxVolumes = 32;
inline constexpr size_t kLiquaMaxItems = 64; // fills, emitters, drains per volume

struct LiquaFillDesc { Vec3 lo{}, hi{}; uint32_t material = 0; Real temperature = Real::fromInt(20); };
struct LiquaDrainDesc { Vec3 lo{}, hi{}; };

struct LiquaVolumeDesc {
    std::string id;
    LiquaParams params;
    std::array<std::string, kLiquaMaxMaterials> presets{}; // preset name per material slot ("" = custom/unused)
    uint32_t materialCount = 1;
    uint32_t substeps = 2;
    std::vector<LiquaFillDesc> fills;
    std::vector<BasicLiquaEmitter<Real>> emitters;
    std::vector<LiquaDrainDesc> drains;
    bool flip = false;      // pressure-grid family
    bool apic = false;      // affine transfer instead of FLIP
    bool nereid = false;
    std::optional<LiquaFloodScene> flood;
    bool terrain = false;    // the host turns its ground into `sdf` (liquaHeightSdf) before spawning
    BasicLiquaSdf<Real> sdf; // static geometry the liquid flows over (empty: none); not part of the JSON
    double renderRadius = 0; // metres; 0 = 0.6 * spacing * h
    uint8_t renderResolution = 0; // 0 auto, 1 full, 2 half (render.resolution "auto" | "full" | "half")
    bool renderMesh = false;
    bool renderWalls = false;     // render.walls: draw the container as glass walls
    bool limitAuthored = false;   // "limit" given (else the host sets params.limitLo/Hi, e.g. to the map)
    bool zone = false;            // "zone": particles only around a point (LiquaZone)
    bool zoneCamera = false;      // zone.follow "camera": view-only, the game view runs it around its camera
    LiquaZone zoneDesc;           // radius, depth, margin, center, level (the state fields stay default)
};

inline const char* liquaPresetName(LiquaPreset p) {
    switch (p) {
    case LiquaPreset::Water: return "water";
    case LiquaPreset::Oil: return "oil";
    case LiquaPreset::Honey: return "honey";
    case LiquaPreset::Mud: return "mud";
    case LiquaPreset::Lava: return "lava";
    }
    return "water";
}
inline bool liquaPresetFromName(const std::string& name, LiquaPreset& out) {
    for (uint32_t i = 0; i <= uint32_t(LiquaPreset::Lava); ++i)
        if (name == liquaPresetName(LiquaPreset(i))) { out = LiquaPreset(i); return true; }
    return false;
}

// Parses and validates one volume (liquid_file.fdg). On failure returns false with a message naming the field.
inline bool liquaParseVolume(const Json& j, LiquaVolumeDesc& d, std::string& err) {
    d = LiquaVolumeDesc{};
    auto& p = d.params;
    try {
        fledge::RuleRows in(j, fledge::RuleFile::LiquidVolume);
        in(d.id);
        const auto solver = in.next();
        d.flip = solver != 0, d.apic = solver == 2;
        in.real(p.boxLo, p.boxHi, p.h, p.spacing);
        if (in.next()) in.real(p.gravity);
        p.iterations = int(in.next());
        in.real(p.ambientTemp, p.density);
        in(d.substeps);
        if (const size_t count = in.many()) {
            d.materialCount = uint32_t(count);
            for (size_t i = 0; i < count; ++i) {
                const auto preset = LiquaPreset(in.next());
                d.presets[i] = liquaPresetName(preset);
                auto& m = p.materials[i] = liquaPreset<Real>(preset);
                in.real(m.viscosity, m.viscosityCold, m.hotTemp, m.coldTemp, m.cohesion, m.coolRate, m.diffusion, m.solidTemp, m.yieldSpeed);
                in(m.solidifies);
            }
        } else d.presets[0] = "water";
        const bool open = in.next() != 0;
        if (!validLiquaParams(p)) { err = "parameters out of range (box, h, spacing, iterations, materials)"; return false; }
        p.open = open;
        in.list(d.fills, [&](LiquaFillDesc& f) { in.real(f.lo, f.hi), in(f.material), f.temperature = p.ambientTemp, in.real(f.temperature); });
        in.list(d.emitters, [&](BasicLiquaEmitter<Real>& e) {
            in.real(e.position, e.velocity, e.radius), in(e.material), e.temperature = p.ambientTemp, in.real(e.temperature), in(e.enabled);
        });
        in.list(d.drains, [&](LiquaDrainDesc& r) { in.real(r.lo, r.hi); });
        in(d.nereid, d.terrain);
        d.renderRadius = std::bit_cast<double>(in.next());
        in(d.renderResolution, d.renderWalls, d.renderMesh, d.limitAuthored);
        if (d.limitAuthored) in.real(p.limitLo, p.limitHi);
        in(d.zone);
        if (d.zone) {
            auto& z = d.zoneDesc;
            in.real(z.radius, z.depth, z.margin);
            const Vec3 mid = (p.boxLo + p.boxHi) * Real::fromRatio(1, 2);
            z.center = {mid.x, Real{}, mid.z};
            if (in.next()) in.real(z.center.x, z.center.z);
            in(z.hasLevel);
            if (z.hasLevel) in.real(z.level);
            in(d.zoneCamera);
        }
        if (in.next()) d.flood = liquaReadFlood(in);
    } catch (const std::runtime_error& e) { err = e.what(); return false; }
    if (d.flip) {
        LiquaSolver check;
        FlipGrid grid;
        if (d.terrain || p.open || d.materialCount != 1 || d.presets[0] != "water" ||
            !flipWater(p.materials[0]) || !check.configure(p) || !flipGrid(check,grid)) {
            err = "solver: flip/apic needs one water material and a closed bounded box aligned to h";
            return false;
        }
    }
    return true;
}

inline Json liquaVolumeJson(const LiquaVolumeDesc& d) {
    const auto& p = d.params;
    fledge::RuleRow to;
    to(d.id)(d.apic ? 2 : d.flip ? 1 : 0).real(p.boxLo, p.boxHi, p.h, p.spacing)(d.substeps)(p.iterations).real(p.gravity, p.ambientTemp, p.density)(d.materialCount);
    for (uint32_t i = 0; i < d.materialCount; ++i) {
        LiquaPreset preset = LiquaPreset::Water;
        liquaPresetFromName(d.presets[i], preset);
        const auto base = liquaPreset<Real>(preset);
        const auto& m = p.materials[i];
        to(int64_t(preset)).real(m.viscosity, base.viscosity, m.viscosityCold, base.viscosityCold, m.hotTemp, base.hotTemp, m.coldTemp, base.coldTemp, m.cohesion, base.cohesion);
        to.real(m.coolRate, base.coolRate, m.diffusion, base.diffusion, m.solidTemp, base.solidTemp, m.yieldSpeed, base.yieldSpeed)(m.solidifies)(base.solidifies);
    }
    to(int64_t(d.fills.size()));
    for (const auto& f : d.fills) to.real(f.lo, f.hi)(f.material).real(f.temperature);
    to(int64_t(d.emitters.size()));
    for (const auto& e : d.emitters) to.real(e.position, e.velocity, e.radius)(e.material).real(e.temperature)(e.enabled);
    to(int64_t(d.drains.size()));
    for (const auto& r : d.drains) to.real(r.lo, r.hi);
    to(d.nereid)(d.terrain)(p.open)(p.open && d.limitAuthored);
    if (p.open && d.limitAuthored) to.real(p.limitLo, p.limitHi);
    to(d.zone);
    if (d.zone) {
        const auto& z = d.zoneDesc;
        to.real(z.radius, z.depth, z.margin, z.center.x, z.center.z)(z.hasLevel);
        if (z.hasLevel) to.real(z.level);
        to(d.zoneCamera);
    }
    to(d.flood.has_value());
    if (d.flood) liquaWriteFlood(to, *d.flood);
    to(std::bit_cast<int64_t>(d.renderRadius))(d.renderResolution)(d.renderMesh)(d.renderWalls);
    return to.written(fledge::RuleFile::LiquidVolume);
}

inline bool liquaValidateVolumes(const std::vector<LiquaVolumeDesc>& volumes, std::string& err) {
    if (std::count_if(volumes.begin(), volumes.end(), [](const auto& v) { return v.flood.has_value(); }) > 1) {
        err = "flood: only one NEREID grid per world";
        return false;
    }
    if (std::count_if(volumes.begin(), volumes.end(), [](const auto& v) { return v.renderMesh; }) > 1) {
        err = "render.surface: select mesh on at most one tank per map";
        return false;
    }
    return true;
}

// Parses a whole "liqua" section (null or missing = no volumes). Rejects duplicate ids.
inline bool liquaParseSection(const Json& section, std::vector<LiquaVolumeDesc>& out, std::string& err) {
    out.clear();
    if (section.isNull()) return true;
    const Json& vols = section["volumes"];
    if (!section.isObject() || (!vols.isNull() && !vols.isArray())) { err = "liqua: expected { \"volumes\": [...] }"; return false; }
    if (vols.size() > kLiquaMaxVolumes) { err = "liqua.volumes: at most 32"; return false; }
    for (size_t i = 0; i < vols.size(); ++i) {
        LiquaVolumeDesc d;
        std::string e;
        if (!liquaParseVolume(vols[i], d, e)) { err = "liqua.volumes[" + std::to_string(i) + "]: " + e; return false; }
        for (const auto& o : out) if (o.id == d.id) { err = "liqua.volumes[" + std::to_string(i) + "]: duplicate id " + d.id; return false; }
        out.push_back(std::move(d));
    }
    return liquaValidateVolumes(out, err);
}

// "bounds": "open" without an authored "limit": the map's extents (its "size" in metres), 16 m below the box and
// 64 m above it. Game hosts call it before liquaHeightSdf.
inline void liquaDefaultLimit(LiquaVolumeDesc& d, const Json& map) {
    auto& p = d.params;
    if (!p.open || d.limitAuthored) return;
    const Json& sz = map["size"];
    const Real mw = sz.isArray() ? Real::fromInt(sz[0].integer(0)) : Real{}, mh = sz.isArray() ? Real::fromInt(sz[1].integer(0)) : Real{};
    p.limitLo = {std::min(Real{}, p.boxLo.x), p.boxLo.y - Real::fromInt(16), std::min(Real{}, p.boxLo.z)};
    p.limitHi = {std::max(mw, p.boxHi.x), p.boxHi.y + Real::fromInt(64), std::max(mh, p.boxHi.z)};
}

// Builds the solver of a volume (configured, filled). False when the solver refuses the parameters.
inline bool liquaBuildVolume(const LiquaVolumeDesc& d, LiquaVolume& vol) {
    vol = LiquaVolume{};
    vol.substeps = d.substeps;
    vol.flip = d.flip || d.apic;
    vol.solver.setApic(d.apic);
    if (!vol.solver.configure(d.params) || !vol.solver.setSdf(d.sdf)) return false;
    for (const auto& f : d.fills) vol.solver.fillBox(f.lo, f.hi, f.material, f.temperature);
    if (!d.sdf.values.empty()) {   // fills stop at the static geometry: no particle starts inside the ground
        auto& s = vol.solver;
        const Real invH = Real::fromInt(1) / d.params.h;
        s.drainIf([&](const Vec3& w) {
            Real dist;
            Vec3 n;
            return s.sampleSdf((w - d.params.boxLo) * invH, dist, n) && dist < s.params().particleRadius;
        });
    }
    if (vol.flip) {
        FlipGrid grid;
        return !d.terrain && d.materialCount == 1 && flipWater(d.params.materials[0]) && flipGrid(vol.solver,grid);
    }
    return true;
}

// Ground under a volume as its static boundary: samples height(x, z) (world metres, Real) on a grid of h/2 over
// the container (coarser when the grid would pass 1M samples) and stores the distance to the ground along its
// normal, (y - ground) / sqrt(1 + |grad ground|^2): positive above, negative below. Empty when the ground stays
// below the container (nothing to collide with). Deterministic for a deterministic height function.
// Open volumes (params.open): the grid covers the limit's x/z instead of the box, and in y the box top down to
// 1 m below the lowest ground there, so the liquid finds the ground wherever it flows.
template <class HeightFn>
inline BasicLiquaSdf<Real> liquaHeightSdf(const LiquaParams& p, HeightFn&& height) {
    BasicLiquaSdf<Real> g;
    Vec3 lo = p.boxLo, hi = p.boxHi;
    if (p.open) {
        lo.x = p.limitLo.x; lo.z = p.limitLo.z; hi.x = p.limitHi.x; hi.z = p.limitHi.z;
        // lowest ground on a coarse pass (1 m) sets the floor of the grid
        Real low = lo.y;
        for (Real z = lo.z; z <= hi.z; z = z + Real::fromInt(1))
            for (Real x = lo.x; x <= hi.x; x = x + Real::fromInt(1)) { const Real hc = height(x, z); if (hc < low) low = hc; }
        lo.y = std::max(low - Real::fromInt(1), p.limitLo.y);
    }
    const Vec3 size = hi - lo;
    Real cell = p.h / Real::fromInt(2);
    auto count = [&](Real len) { return uint32_t((len / cell).floorInt()) + 2u; };
    while (uint64_t(count(size.x)) * count(size.y) * count(size.z) > (uint64_t(1) << 20)) cell = cell * Real::fromInt(2);
    g.dims = {std::max(count(size.x), 2u), std::max(count(size.y), 2u), std::max(count(size.z), 2u)};
    g.origin = lo;
    g.cell = cell;
    const uint32_t nx = g.dims[0], ny = g.dims[1], nz = g.dims[2];
    std::vector<Real> ground(size_t(nx) * nz), slope(size_t(nx) * nz);
    Real top = Real::fromInt(-1000000);
    for (uint32_t z = 0; z < nz; ++z)
        for (uint32_t x = 0; x < nx; ++x) {
            const Real wx = lo.x + cell * Real::fromInt(x), wz = lo.z + cell * Real::fromInt(z);
            const Real hc = height(wx, wz);
            const Real gx = (height(wx + cell, wz) - height(wx - cell, wz)) / (cell * Real::fromInt(2));
            const Real gz = (height(wx, wz + cell) - height(wx, wz - cell)) / (cell * Real::fromInt(2));
            ground[x + size_t(nx) * z] = hc;
            slope[x + size_t(nx) * z] = Real::fromInt(1) / fxSqrt(Real::fromInt(1) + gx * gx + gz * gz);
            if (top < hc) top = hc;
        }
    if (top < lo.y) return {};
    g.values.resize(size_t(nx) * ny * nz);
    for (uint32_t z = 0; z < nz; ++z)
        for (uint32_t y = 0; y < ny; ++y)
            for (uint32_t x = 0; x < nx; ++x) {
                const size_t c = x + size_t(nx) * z;
                const Real wy = lo.y + cell * Real::fromInt(y);
                g.values[x + size_t(nx) * (y + size_t(ny) * z)] = (wy - ground[c]) * slope[c];
            }
    return g;
}

struct LiquaSpawned { Entity volume = kNullEntity; std::vector<Entity> links; };

// Creates the volume entity and its emitter / drain / NEREID link entities. The NEREID link needs
// installNereidHandover in setup; without it the link component cannot be added and nereid is ignored. A zone
// (not "follow": "camera") gets a LiquaZone on the volume entity: installZones in setup.
// A flood volume requires a resolved live NEREID body and a free flood resource.
inline LiquaSpawned liquaSpawn(World& world, const LiquaVolumeDesc& d, bool nereidInstalled,
                               Entity floodBody = kNullEntity) {
    LiquaSpawned s;
    if (d.flood) {
        const auto* body = world.alive(floodBody) ? world.tryGetConst<lib::nereid::WaterBodyComponent>(floodBody) : nullptr;
        if (!body || !lib::nereid::validWaterBody(*body) || world.resourceConst<lib::nereid::WaterFloodResource>())
            return s;
    }
    LiquaVolume vol;
    if (!liquaBuildVolume(d, vol)) return s;
    s.volume = world.create();
    world.add<LiquaVolume>(s.volume, std::move(vol));
    LiquaLook look;
    for (uint32_t i = 0; i < d.materialCount && i < kLiquaMaxMaterials; ++i) {
        LiquaPreset p;
        if (liquaPresetFromName(d.presets[i], p)) look.presets[i] = uint8_t(p);
    }
    look.radiusMm = uint32_t(d.renderRadius * 1000.0 + 0.5);
    look.resolution = d.renderResolution;
    look.mesh = d.renderMesh;
    look.walls = d.renderWalls ? 1 : 0;
    world.add<LiquaLook>(s.volume, look);
    if (d.zone) {
        LiquaZone z = d.zoneDesc;
        z.volume = s.volume;
        world.add<LiquaZone>(s.volume, z);
    }
    for (const auto& e : d.emitters) {
        Entity le = world.create();
        LiquaEmitterLink link; link.volume = s.volume; link.emitter = e;
        world.add<LiquaEmitterLink>(le, link);
        s.links.push_back(le);
    }
    for (const auto& r : d.drains) {
        Entity le = world.create();
        LiquaDrainLink link; link.volume = s.volume; link.lo = r.lo; link.hi = r.hi;
        world.add<LiquaDrainLink>(le, link);
        s.links.push_back(le);
    }
    if (d.flood) {
        world.setResource<lib::nereid::WaterFloodResource>(d.flood->bind(floodBody));
        for (auto link : d.flood->links) {
            link.volume = s.volume;
            const auto entity = world.create();
            world.add<LiquaFloodLink>(entity,link);
            s.links.push_back(entity);
        }
    }
    if (d.nereid && nereidInstalled) {
        Entity le = world.create();
        LiquaNereidLink link; link.volume = s.volume;
        world.add<LiquaNereidLink>(le, link);
        s.links.push_back(le);
    }
    return s;
}

// Headless preview of one volume (Studio / MCP "simulate"): runs ticks with its emitters and drains and reports
// what happened. Deterministic in the deterministic mode (same desc, same ticks -> same hash).
struct LiquaRunStats {
    uint32_t particles = 0, emitted = 0, drained = 0, frozen = 0, lost = 0;   // lost: left an open volume's limit
    uint32_t zoneSpawned = 0, zoneReturned = 0;   // particle zone: filled from its water / given back
    double meanY = 0, maxY = 0, maxSpeed = 0, minX = 0, maxX = 0, minZ = 0, maxZ = 0, meanTemp = 0;
    uint64_t steps = 0, hash = 0;
};
template<class Step> inline LiquaRunStats liquaRunWith(const LiquaVolumeDesc& d, int ticks, Step step,
    const std::function<void(LiquaSolver&,uint32_t)>& afterTick = {}) {
    if (d.flood && !afterTick) throw std::invalid_argument("flood: preview requires a bound NEREID grid");
    LiquaRunStats st;
    LiquaVolume vol;
    if (!liquaBuildVolume(d, vol)) return st;
    std::vector<BasicLiquaEmitter<Real>> emitters = d.emitters;
    LiquaZone zone = d.zoneDesc;   // headless: no NEREID bodies, the zone's level is its water
    auto zoneTick = [&] {
        if (!d.zone) return;
        const auto r = liquaZoneUpdate(vol.solver, zone, zone.center, liquaZoneWater(nullptr, zone, zone.center));
        st.zoneSpawned += r.spawned; st.zoneReturned += r.returned;
    };
    zoneTick();
    for (int t = 0; t < ticks; ++t) {   // same order as stepVolumes: substeps, then the drains once per tick
        for (uint32_t s = 0; s < vol.substeps; ++s) {
            for (auto& e : emitters) st.emitted += vol.solver.emit(e);
            step(vol.solver);
            ++st.steps;
        }
        for (const auto& r : d.drains) st.drained += vol.solver.drainBox(r.lo, r.hi);
        st.lost += vol.solver.removeOutsideLimit();
        zoneTick();
        if (afterTick) afterTick(vol.solver,uint32_t(t));
    }
    const auto& sv = vol.solver;
    st.particles = uint32_t(sv.size());
    st.minX = st.minZ = 1e30; st.maxX = st.maxZ = st.maxY = -1e30;
    const double h = sv.params().h.toDouble();
    for (size_t i = 0; i < sv.size(); ++i) {
        const auto w = sv.worldPosition(i);
        const double x = w.x.toDouble(), y = w.y.toDouble(), z = w.z.toDouble();
        st.meanY += y; st.maxY = std::max(st.maxY, y);
        st.minX = std::min(st.minX, x); st.maxX = std::max(st.maxX, x);
        st.minZ = std::min(st.minZ, z); st.maxZ = std::max(st.maxZ, z);
        const auto& v = sv.velocities()[i];
        st.maxSpeed = std::max(st.maxSpeed, std::sqrt(v.lengthSq().toDouble()) * h);
        st.meanTemp += sv.temperatures()[i].toDouble();
        if (sv.frozen(i)) ++st.frozen;
    }
    if (st.particles) { st.meanY /= st.particles; st.meanTemp /= st.particles; }
    else st.minX = st.maxX = st.minZ = st.maxZ = st.maxY = 0;
    st.hash = sv.hash();
    return st;
}

inline LiquaRunStats liquaRun(const LiquaVolumeDesc& d, int ticks) {
    if (!d.flip && !d.apic) return liquaRunWith(d,ticks,[](LiquaSolver& s){ s.step(); });
    FlipWork<Real> work;
    return liquaRunWith(d,ticks,[&](LiquaSolver& s) {
        if (!flipStep(s,work)) throw std::runtime_error("FLIP refused the preview batch");
    });
}

} // namespace nemi::fluid
