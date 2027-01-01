// Files of LIQUA volumes in Fledge (engine/fledge/liquid_file.fdg) against what the C++ made of them before: all numbers read, and the way back.
#include "Spoilt.h"
#include "engine/fluid/LiquaData.h"
using namespace nemi;
using namespace nemi::fluid;
using namespace spoilt;

namespace {
#ifdef LAB
constexpr bool kTexts = true;
#else
constexpr bool kTexts = false;
#endif
void tell(told::Told& t, const LiquaVolumeDesc& d) {
    const auto& p = d.params;
    t(d.id), t(d.materialCount), t(d.substeps), t(d.flip), t(d.apic), t(d.nereid), t(d.terrain), t(d.renderResolution), t(d.renderMesh), t(d.renderWalls);
    t(d.limitAuthored), t(d.zone), t(d.zoneCamera), t.n(std::bit_cast<int64_t>(d.renderRadius));
    for (const auto& x : d.presets) t(x);
    for (const auto& x : {p.gravity, p.boxLo, p.boxHi, p.limitLo, p.limitHi, d.zoneDesc.center}) t(x);
    for (const auto x : {p.h, p.spacing, p.dt, p.density, p.ambientTemp, d.zoneDesc.radius, d.zoneDesc.depth, d.zoneDesc.margin, d.zoneDesc.level}) t(x);
    t(p.iterations), t(p.open), t(d.zoneDesc.hasLevel);
    for (const auto& m : p.materials) {
        for (const auto x : {m.viscosity, m.viscosityCold, m.hotTemp, m.coldTemp, m.cohesion, m.coolRate, m.diffusion, m.solidTemp, m.yieldSpeed}) t(x);
        t(m.solidifies);
    }
    for (const auto& f : d.fills) t(f.lo), t(f.hi), t(f.material), t(f.temperature);
    for (const auto& e : d.emitters) t(e.position), t(e.velocity), t(e.radius), t(e.material), t(e.temperature), t(e.enabled);
    for (const auto& r : d.drains) t(r.lo), t(r.hi);
    t(d.flood.has_value());
    if (d.flood) {
        const auto& g = d.flood->grid;
        t(d.flood->surfaceId), t(g.gridCm), t(g.originXcm), t(g.originZcm);
        for (const auto& c : g.cells) t(c.x), t(c.z), t(c.groundCm);
        for (const auto& c : g.ports) t(c.x), t(c.z), t(c.kind), t(c.maxCmPerTick);
        for (const auto& l : d.flood->links) t(l.x), t(l.z), t(l.release), t(l.lipCm), t(l.maxIntake), t(l.jetCmPerSec);
    }
    t(liquaVolumeJson(d).dump(0));
}
// A file with one thing spoilt may be wrong in two ways; which one is told first does not count.
[[noreturn]] void wrong(const std::string& fault) { throw JsonError(kTexts ? fault : "wrong"); }
void volume(const Json& j, told::Told& t) {
    LiquaVolumeDesc d;
    std::string fault;
    if (!liquaParseVolume(j, d, fault)) wrong(fault);
    tell(t, d);
    LiquaVolumeDesc again;
    t(liquaParseVolume(liquaVolumeJson(d), again, fault)), t(fault);
}
void map(const Json& j, told::Told& t) {
    std::vector<LiquaVolumeDesc> all;
    std::string fault;
    if (!liquaParseSection(j, all, fault)) wrong(fault);
    for (const auto& d : all) tell(t, d);
}
const char* kFiles =
#include "liquid_files.inc"
    ;
const Kind kinds[] = {{"volume", volume}, {"map", map}};
} // namespace

#ifndef LAB
int main() {
    auto files = load(kFiles);
    const bool fixed = std::is_same_v<Real, Fixed>;
    const uint64_t expected[] = {fixed ? 0x417652688af938f4ull : 0xd156ba88f6d91f26ull, fixed ? 0xcaeb5cf4870a07a4ull : 0x36482fe1111f6e9aull};
    return run("liquids", files, kinds, expected);
}
#endif
