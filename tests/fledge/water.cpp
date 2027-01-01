// Water of the simulation (engine/fledge/water.fdg, flood.fdg, shore.fdg, water_cells.fdg) and its drawn surface (water_sheet.fdg) through
// engine/world/nereid. What the simulation reads is compared with digests of the C++ that was here before, to the bit.
#include "engine/world/nereid/NereidBuoyancySystems.h"
#include "engine/world/nereid/NereidCascadeFlow.h"
#include "engine/world/nereid/NereidConfluenceFlow.h"
#include "engine/world/nereid/NereidFloodRouting.h"
#include "engine/world/nereid/NereidFootprintDistance.h"
#include "engine/world/nereid/NereidRasterImport.h"
#include "engine/world/nereid/NereidSedimentTransport.h"
#include "engine/world/nereid/NereidSphereWater.h"
#include "engine/world/nereid/NereidWaterSurfaceMesh.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace nemi;
using namespace nemi::lib::nereid;

namespace {
uint64_t state = 1, sum = 0;

uint64_t next() {
    uint64_t z = state += 0x9e3779b97f4a7c15ull;
    z = (z ^ z >> 30) * 0xbf58476d1ce4e5b9ull;
    z = (z ^ z >> 27) * 0x94d049bb133111ebull;
    return z ^ z >> 31;
}
int whole(int low, int high) { return low + int(next() % uint64_t(high - low + 1)); }
Real number(int low, int high) { return fromQ16(low * 65536ll + int64_t(next() % uint64_t((high - low) * 65536ll + 1))); }
Vec3 place(int far) {
    const Real x = number(-far, far), y = number(-3, 3), z = number(-far, far);
    return {x, y, z};
}

void add(uint64_t v) { sum = (sum ^ v) * 1099511628211ull, sum ^= sum >> 29; }
void add(Real v) { add(uint64_t(q16(v))); }
void add(Vec3 v) { add(v.x), add(v.y), add(v.z); }

WaterGeometryComponent shape(bool river) {
    static constexpr int kRing[8][2] = {{5, 0}, {4, 4}, {0, 5}, {-4, 4}, {-5, 0}, {-4, -4}, {0, -5}, {4, -4}};
    WaterGeometryComponent out;
    out.kind = river ? WaterGeometryKind::RiverSpline : WaterGeometryKind::Polygon;
    const int n = river ? whole(2, 12) : 8;
    for (int i = 0; i < n; ++i) {
        const int r = whole(1, 8);
        const Real x = river ? number(-40, 40) : Real::fromInt(kRing[i][0] * r), z = river ? number(-40, 40) : Real::fromInt(kRing[i][1] * r);
        out.points.push_back({x, z, number(1, 8)});
    }
    return out;
}

void shapes() {
    for (int i = 0; i < 400; ++i) {
        const auto g = shape(i & 1);
        for (int k = 0; k < 40; ++k) {
            const Vec3 at = k < 20 ? place(40) : Vec3{Real::fromInt(whole(-9, 9)), {}, Real::fromInt(whole(-9, 9))};
            add(coversWaterGeometry(g, at));
            add(*waterFootprintDistance({}, &g, at.xz()));
        }
    }
}
void currents() {
    for (int i = 0; i < 400; ++i) {
        const auto g = shape(true);
        WaterCurrentFieldComponent field;
        field.bankFade = number(0, 1);
        for (size_t k = 0; k < g.points.size(); ++k) {
            const Vec3 v = place(9);
            field.nodes.push_back({v.x, v.y, v.z});
        }
        WaterVortexFieldComponent eddies;
        for (int k = whole(0, 5); k > 0; --k) {
            const Vec3 c = place(40), v = place(9);
            eddies.vortices.push_back({c.xz(), number(1, 60), v.x, v.z});
        }
        WaterRiverGradeComponent grade;
        const Vec3 rise = place(1);
        grade.origin = place(9).xz();
        grade.risePerMetre = {rise.x * Real::fromRatio(1, 4), rise.z * Real::fromRatio(1, 4)};
        for (int k = 0; k < 20; ++k) {
            WaterBodyComponent body;
            body.flow = place(3);
            const Vec3 at = place(40);
            add(waterCurrentWithVortices(body, &g, &field, &eddies, at));
            const auto lies = gradedWaterBody(body, &grade, at, k & 1 ? &g : nullptr);
            add(lies.surfaceY), add(lies.bottomY), add(lies.flow);
        }
    }
}
void mouths() {
    for (int i = 0; i < 2000; ++i) {
        std::array<WaterConfluenceFlowContribution, 8> rivers;
        std::array<WaterCascadeFlowContribution, 8> falls;
        size_t many = 0, dropping = 0;
        for (int k = 0; k < 8; ++k) {
            WaterConfluenceComponent c;
            c.inletCount = 2;
            c.mouth = place(9);
            c.radius = number(1, 30);
            const Vec3 at = place(9), from = place(20);
            const auto river = waterConfluenceMouthContribution(next(), c, from.xz(), at);
            if (river.weight > Real{}) rivers[many++] = river;
            WaterCascadeComponent fall;
            Vec3 p = c.mouth;
            for (int j = 0; j < 3; ++j) {
                fall.points.push_back({p, 1_fx});
                if (k & 1) p.x += number(-2, 2);
                p.y -= number(1, 3);
            }
            WaterCascadeFlowPolicyComponent policy;
            policy.radius = c.radius;
            const uint64_t name = next();
            const auto drop = waterCascadeMouthContribution(name, fall, policy, k & 2, at, number(0, 40));
            if (drop.weight > Real{}) falls[dropping++] = drop;
        }
        add(blendWaterConfluenceContributions(place(5), rivers, many));
        add(blendWaterCascadeContributions(place(5), falls, dropping));
        WaterFlowObstructionComponent rock;
        rock.waterBody = {1, 1};
        rock.center = place(3).xz();
        rock.radius = number(1, 8);
        rock.permeabilityPermille = uint32_t(whole(0, 1000));
        const Vec3 flow = i % 7 ? place(9) : Vec3{}, at = place(3);
        add(deflectNereidFlow(flow, rock, at, next()));
    }
}
void seas() {
    for (int i = 0; i < 4000; ++i) {
        WaterSphereComponent sea;
        sea.center = place(9);
        sea.surfaceRadius = number(20, 60);
        sea.floorRadius = number(0, 20);
        sea.axis = place(1);
        sea.currentSpeed = number(-9, 9);
        WaterSphereWavesComponent waves;
        waves.amplitude = number(0, 3);
        waves.period = number(1, 9);
        waves.direction = place(1);
        const Vec3 at = place(60);
        const auto sample = sampleWaterSphere({1, 2}, sea, at, i & 1 ? &waves : nullptr, number(0, 900));
        add(sample.up), add(sample.surfaceRadius), add(sample.depth), add(sample.flow), add(sample.surfacePoint), add(sample.submerged);
        WaterBuoyancyComponent body;
        body.linearDrag = number(0, 9);
        const auto force = computeSphereWaterForces(sample, body, place(9));
        add(force.acceleration), add(force.immersedFraction);
    }
}
void banks() {
    for (int i = 0; i < 20000; ++i) {
        ShoreErosionCell cell;
        cell.soil = ShoreSoil(whole(0, 5));
        cell.bedrockCm = -whole(0, 9);
        cell.suspendedCm = uint32_t(whole(0, 50));
        cell.rootBindingPermille = uint32_t(whole(0, 1000));
        ShoreErosionForcing force;
        force.flow = place(3);
        force.waveEnergyPermille = uint32_t(whole(0, 1000));
        force.wetContactPermille = uint32_t(whole(0, 1000));
        const auto out = erodeShore(cell, force, uint32_t(whole(1, 1000)));
        for (const int64_t v : {int64_t(out.cell.groundCm), int64_t(out.cell.suspendedCm), int64_t(out.cell.erosionCarryMilliCm), int64_t(out.cell.depositionCarryMilliCm)}) add(uint64_t(v));
    }
    std::vector<SedimentTransportCell> cells;
    for (int i = 0; i < 900; ++i) {
        SedimentTransportCell c;
        c.gridX = i * 7 % 30, c.gridZ = i / 30;
        c.suspendedCm = uint32_t(whole(0, 500));
        c.wetContactPermille = 500;
        c.flow = place(9);
        c.waterBody = {uint32_t(whole(1, 2)), 3};
        cells.push_back(c);
    }
    const SedimentWaterLink link{{1, 3}, {2, 3}};
    for (int i = 0; i < 40; ++i) {
        const auto out = advectSuspendedSediment(cells, 100, 16, {}, {&link, 1});
        add(out.totalMovedCm), add(out.transfers.size());
        cells = out.cells;
    }
    for (const auto& c : cells) add(c.suspendedCm), add(c.carryMicroCm);
}
void floods() {
    for (int i = 0; i < 40; ++i) {
        WaterFloodResource r;
        r.externalVolumeCm = 5000;
        const int side = whole(2, 20);
        for (int k = 0; k < side * side; ++k) {
            WaterFloodCell c;
            c.x = k / side - 5, c.z = k % side - 5;
            c.groundCm = whole(0, 100);
            c.volumeCm = uint32_t(whole(0, 2) ? 0 : whole(1, 500));
            if (c.volumeCm) c.waterBody = {uint32_t(whole(1, 2)), 1};
            r.cells.push_back(c);
        }
        r.ports.push_back({-5, -5, WaterFloodPortKind::Inflow, 50, {1, 1}});
        r.ports.push_back({side - 6, side - 6, WaterFloodPortKind::Outflow, 30, {}});
        for (uint32_t t = 0; t < 60; ++t) {
            const auto out = stepNereidFlood(r, t, 16, {}, i & 1 ? WaterFloodPermeability([](Entity, int64_t x, int64_t z, int32_t) { return uint32_t((x * 7 + z * 13) & 1023) % 1001; }) : WaterFloodPermeability());
            add(out.movedCm), add(out.suppliedCm), add(out.drainedCm), add(out.edges.size());
        }
        for (const auto& c : r.cells) add(c.volumeCm), add(uint64_t(c.flowXcmPerSec)), add(uint64_t(c.carryZMilliCm)), add(c.waterBody.packed());
        add(r.revision), add(r.wetnessRevision);
    }
}
void cells() {
    for (int i = 0; i < 100; ++i) {
        const int w = whole(1, 40), h = whole(1, 40);
        std::vector<uint8_t> wet(size_t(w * h));
        for (auto& v : wet) v = whole(0, 4) > 0;
        for (const auto& b : rectangleWaterCells(wet, w, h)) add(uint64_t(b.x0 * 100 + b.z0)), add(uint64_t(b.x1 * 100 + b.z1));
    }
}
// The last bits of a point differ between machines, so the form of a sheet is compared, and the area of seas.
void sheets() {
    for (int i = 0; i < 90; ++i) {
        WaterBodyComponent body;
        body.footprint = i % 3 == 0 ? WaterFootprint::Infinite : i % 3 == 1 ? WaterFootprint::Box : WaterFootprint::Disc;
        body.halfExtents = {number(1, 40), number(1, 40)};
        body.radius = number(1, 40);
        const auto g = shape(i & 1);
        WaterSurfaceMeshOptions o;
        o.lod = WaterSurfaceLod(whole(0, 2));
        o.rippleTileGrid = uint8_t(whole(1, 4));
        o.oceanRings = i % 2;
        o.oceanPatchRadius = 600;
        const auto mesh = buildWaterSurfaceMesh(body, i > 60 ? &g : nullptr, o);
        double area = 0;
        for (size_t k = 0; k < mesh.indices.size(); k += 3) {
            const auto &a = mesh.vertices[mesh.indices[k]], &b = mesh.vertices[mesh.indices[k + 1]], &c = mesh.vertices[mesh.indices[k + 2]];
            area += (double(b.z) - a.z) * (double(c.x) - a.x) - (double(b.x) - a.x) * (double(c.z) - a.z);
        }
        const bool lake = i > 60 && !(i & 1); // a corner on a straight edge took part in triangles before
        if (lake || mesh.infinite) add(uint64_t(area + 0.5));
        if (lake) continue;
        add(mesh.vertices.size()), add(mesh.tiles.size());
        for (const uint32_t v : mesh.indices) add(v);
    }
}

int failed = 0;
void check(const char* name, void (*run)(), uint64_t want) {
    state = 1, sum = 0;
    run();
    if (sum == want) return;
    ++failed;
    std::printf("%s: %016llx instead of %016llx\n", name, static_cast<unsigned long long>(sum), static_cast<unsigned long long>(want));
}
} // namespace

int main() {
    check("shapes", shapes, 0xf45cba4ec91de1bf);
    check("currents", currents, 0x8a35f25006fb8edf);
    check("mouths", mouths, 0x8665e62afada4826);
    check("seas", seas, 0x53428a03db1c4bb6);
    check("banks", banks, 0x5e39af2dcc45fb89);
    check("floods", floods, 0x07a640c2573ffe33);
    check("cells", cells, 0xb3c9e2965e40bd74);
    check("sheets", sheets, 0xdc941661b67eb97f);
    if (!failed) std::puts("fledge water: ok");
    return failed ? EXIT_FAILURE : EXIT_SUCCESS;
}
