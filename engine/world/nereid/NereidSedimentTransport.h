// NEREID Stage 58: conservative deterministic suspended-sediment advection
// between bank cells. This is NOT a new water solver: NEREID ECS supplies
// stable water-body identity and Fixed X/Z flow for each cell. Equal-area
// cells exchange integer cm-equivalent sediment mass; all updates are
// simultaneous and no soil height is changed by transport itself.
#pragma once
#include "NereidErosion.h"
#include <algorithm>
#include <cstdint>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace nemi::lib::nereid {

struct SedimentTransportCell {
    int64_t gridX=0,gridZ=0;
    uint32_t suspendedCm=0;   // canonical WaterBankSoilComponent field
    uint32_t carryMicroCm=0;  // persisted 1/1,000,000-cm fractional mass
    uint32_t wetContactPermille=0;
    Vec3 flow{};              // from WaterContactComponent, Fixed m/s
    Entity waterBody=kNullEntity;
};
struct SedimentTransportSettings {
    uint32_t maxTransferCmPerTick=32; // cap erosion bursts and bandwidth
};
struct SedimentTransfer {
    int64_t fromX=0,fromZ=0,toX=0,toZ=0;
    uint32_t amountCm=0;
};
// Directed and generation-safe NEREID confluence/cascade connection. A
// downstream neighbour on a different body is accepted ONLY when NEREID
// explicitly publishes inlet -> outlet linkage, never by spatial guesswork.
struct SedimentWaterLink {
    Entity inlet=kNullEntity,outlet=kNullEntity;
};
struct SedimentTransportStep {
    std::vector<SedimentTransportCell> cells; // sorted by grid (X,Z)
    std::vector<SedimentTransfer> transfers;
    uint64_t totalBeforeCm=0,totalAfterCm=0,totalMovedCm=0;
};

inline SedimentTransportStep advectSuspendedSediment(
        std::vector<SedimentTransportCell> input,
        int32_t gridSpacingCm,uint32_t dtMs,
        SedimentTransportSettings settings={},
        std::span<const SedimentWaterLink> linkedBodies={}) {
    if(gridSpacingCm<10 || gridSpacingCm>10000 ||
       dtMs==0 || dtMs>1000 ||
       settings.maxTransferCmPerTick>1000u ||
       input.size()>16384u)
        throw std::invalid_argument("NEREID sediment transport limits");
    if(linkedBodies.size()>1024u)
        throw std::length_error("NEREID sediment water confluence link budget");
    std::vector<uint64_t> links;
    links.reserve(2*linkedBodies.size());
    for(const auto& link:linkedBodies){
        if(!link.inlet.valid() || !link.outlet.valid() ||
           link.inlet==link.outlet)
            throw std::invalid_argument("NEREID invalid sediment water linkage");
        links.push_back(link.inlet.packed());
        links.push_back(link.outlet.packed());
    }
    // Canonical order is independent of ECS allocation / current job order.
    const size_t n=input.size();
    std::vector<int64_t> cells(7*n);
    std::vector<uint64_t> names(n);
    std::vector<int32_t> from(n);
    for(size_t i=0;i<n;++i){
        const auto& c=input[i];
        const int64_t numbers[]={c.gridX,c.gridZ,c.suspendedCm,c.carryMicroCm,c.wetContactPermille,q16(c.flow.x),q16(c.flow.z)};
        std::copy_n(numbers,7,&cells[7*i]);
        names[i]=c.waterBody.packed();
    }
    if(!fledge::orderSediment(cells,names,from))
        throw std::invalid_argument("NEREID duplicate/invalid sediment cell");
    SedimentTransportStep result;
    for(size_t i=0;i<n;++i)result.totalBeforeCm+=uint64_t(cells[7*i+2]);
    const auto moves=fledge::carrySediment(cells,names,links,gridSpacingCm,dtMs,settings.maxTransferCmPerTick);
    result.cells.reserve(n);
    for(size_t i=0;i<n;++i){
        auto& cell=result.cells.emplace_back(input[size_t(from[i])]);
        cell.suspendedCm=uint32_t(cells[7*i+2]);
        cell.carryMicroCm=uint32_t(cells[7*i+3]);
        result.totalAfterCm+=cell.suspendedCm;
    }
    for(size_t i=0;i<moves.size();i+=3){
        const auto& a=result.cells[size_t(moves[i])];
        const auto& b=result.cells[size_t(moves[i+1])];
        result.transfers.push_back({a.gridX,a.gridZ,b.gridX,b.gridZ,uint32_t(moves[i+2])});
        result.totalMovedCm+=uint32_t(moves[i+2]);
    }
    if(result.totalAfterCm!=result.totalBeforeCm)
        throw std::logic_error("NEREID sediment mass is not conserved");
    return result;
}

// Persisted separately from bank soil to avoid changing the existing
// WaterBankSoilComponent schema. The native ECS stage stores one value per
// bank-cell entity, NEVER per blade/plant. Register before Simulation setup.
struct WaterBankSedimentTransportComponent {
    uint32_t carryMicroCm=0;
    uint32_t lastTransportTick=UINT32_MAX;
};
inline void io(Archive& a,WaterBankSedimentTransportComponent& c){
    a(c.carryMicroCm,c.lastTransportTick);
}

} // namespace nemi::lib::nereid
