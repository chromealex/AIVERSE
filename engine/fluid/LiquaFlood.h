#pragma once
// LIQUA owns particles. NEREID owns the heightfield, its ports and its finite
// external reservoir. No cell is written here, even when it is still dry.
#include "LiquaNereid.h"
#include "engine/world/nereid/NereidFloodRouting.h"

namespace nemi::fluid {

// Match a named direction and cell, never a transient port vector index.
// A link retains less than one column of water in transit, in cubic mm.
struct LiquaFloodLink {
    Entity volume = kNullEntity;
    int32_t x = 0, z = 0;
    bool release = false, enabled = true;
    uint32_t lipCm = 10, maxIntake = 256;
    int32_t jetCmPerSec = 100;
    uint64_t carryMm3 = 0;
};

inline bool validFloodLink(const LiquaFloodLink& l) {
    return fledge::liquidLinkOk(l.lipCm, l.maxIntake, l.jetCmPerSec, l.carryMm3);
}

inline void io(Archive& a, LiquaFloodLink& l) {
    a(l.volume, l.x, l.z, l.release, l.enabled, l.lipCm, l.maxIntake, l.jetCmPerSec, l.carryMm3);
    if (!validFloodLink(l)) a.fail();
}

// Half-open bounds give shared edges to exactly one cell, also on negative terrain.
template<class S>
inline bool liquaFloodInside(BasicVec3<S> p, BasicVec3<S> lo, BasicVec3<S> hi) {
    return fledge::liquidHolds(p, lo, hi);
}

// A host can supply a readback from GpuLiquaFlood, one bit per world position.
// The CPU remains responsible for material, capacity and stable removal order.
using LiquaFloodMask = std::function<bool(const LiquaSolver&, Vec3, Vec3, std::vector<uint32_t>&)>;

// GPU-TWIN: exempt — owner handoff and bounded serial reservation of volume.
// Bulk particle classification uses GpuLiquaFlood. Operates on a validated grid.
inline uint32_t exchangeLiquaFlood(LiquaSolver& s, LiquaFloodLink& link,
                                   lib::nereid::WaterFloodResource& grid,
                                   const LiquaFloodMask& classify = {}) {
    namespace nw = lib::nereid;
    if (!link.enabled || !validFloodLink(link) || !s.configured() || s.params().zone ||
        grid.gridCm < 10 || grid.gridCm > 10000 || grid.externalVolumeCm > 1000000000ull ||
        grid.revision == UINT64_MAX) return 0;
    const auto index = nw::findNereidFloodCell(grid, link.x, link.z);
    if (index >= grid.cells.size()) return 0;
    const auto& cell = grid.cells[index];
    const auto kind = link.release ? nw::WaterFloodPortKind::Outflow : nw::WaterFloodPortKind::Inflow;
    const auto port = std::find_if(grid.ports.begin(), grid.ports.end(), [&](const nw::WaterFloodPort& p) {
        return p.x == link.x && p.z == link.z && p.kind == kind;
    });
    if (port == grid.ports.end() || (!link.release && cell.volumeCm && cell.waterBody != port->waterBody))
        return 0;

    // Whole cubic millimetres in both directions (liquid_hold.fdg); the solver and the reservoir change together.
    auto flood = fledge::LiquidFlood{link.x, link.z, link.lipCm, link.maxIntake, link.jetCmPerSec, int64_t(link.carryMm3), grid.gridCm, grid.originXcm, grid.originZcm,
                                     cell.groundCm, cell.volumeCm, cell.flowXcmPerSec, cell.flowZcmPerSec, int64_t(grid.externalVolumeCm)};
    const auto setup = liquaSetup(s.params());
    fledge::LiquidTrade left{};
    uint32_t moved = 0;
    if (link.release) {   // one nozzle sample per tick, paid only after it is in the solver
        const auto drop = fledge::liquidFloodGives(setup, flood, left);
        if (!drop || !s.addParticle((*drop)[0], (*drop)[1])) return 0;
        moved = 1;
    } else {
        if (!fledge::liquidFloodReady(setup, flood)) return 0;
        const auto box = fledge::liquidFloodBox<Real>(flood);
        std::vector<uint32_t> mask;
        const bool ready = classify && classify(s, box[0], box[1], mask) && mask.size() == s.size();
        moved = s.keepFirst(fledge::liquidFloodTakes(setup, flood, s.rows(), ready ? std::span<const uint32_t>(mask) : std::span<const uint32_t>{}, left));
    }
    if (uint64_t(left.store) != grid.externalVolumeCm) ++grid.revision;
    link.carryMm3 = uint64_t(left.kept);
    grid.externalVolumeCm = uint64_t(left.store);
    return moved;
}

inline void installLiquaFlood(Simulation& sim, LiquaFloodMask classify = {}) {
    sim.registerPersistentComponent<LiquaFloodLink>("liqua.flood", 1);
    sim.addSystem(SystemAccess::named("liqua.flood")
                      .read<lib::nereid::WaterBodyComponent, LiquaZone>()
                      .write<LiquaVolume, LiquaFloodLink>()
                      .writeResource<lib::nereid::WaterFloodResource>()
                      .hasOrderedEffects().stage("simulation.fluid"),
                  [classify = std::move(classify)](Simulation& current) {
        namespace nw = lib::nereid;
        World& w = current.world();
        if (!w.resourceConst<nw::WaterFloodResource>()) return;
        w.eachExisting<LiquaFloodLink>([&](Entity, LiquaFloodLink& link) {
            if (!link.enabled || !w.alive(link.volume) || liquaVolumeHasZone(w, link.volume)) return;
            auto* volume = w.tryGet<LiquaVolume>(link.volume);
            if (!volume || !volume->enabled || volume->solverBlocked) return;
            auto& flood = *w.resource<nw::WaterFloodResource>();
            if (!link.release) {
                for (const auto& p : flood.ports) {
                    if (p.x != link.x || p.z != link.z || p.kind != nw::WaterFloodPortKind::Inflow) continue;
                    auto* body = w.tryGetConst<nw::WaterBodyComponent>(p.waterBody);
                    if (!body || !w.alive(p.waterBody) || !nw::validWaterBody(*body)) return;
                }
            }
            exchangeLiquaFlood(volume->solver, link, flood, classify);
        });
    });
}

} // namespace nemi::fluid
