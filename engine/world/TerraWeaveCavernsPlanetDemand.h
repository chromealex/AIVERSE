#pragma once
// Native gameplay demand in simulation-anchor space, not orbit/view space.
// This only chooses complete chart cohorts; existing workers own meshing.
#include "engine/world/TerraWeaveCavernsPlanetRegionSet.h"
#include "engine/world/TerraWeaveCavernsWorldResidency.h"
#include <span>

namespace nemi::terraweave::caverns {
struct CavePlanetObserver {int body=-1;Vec3 simulationPosition{};};
struct CavePlanetDemandConfig {
    uint32_t resolution=8;
    int32_t spacingCm=0; // 0: choose a Q16 interior lattice per region
    int32_t enterCm=1000,leaveCm=1500;
    size_t maxRegions=8,maxVolumeSlots=64;
};
struct CavePlanetDemandRegion {
    uint64_t id=0;
    size_t slots=0;
    Real distance{};
    bool pinned=false;
};
struct CavePlanetDemand {
    std::map<std::string,std::vector<uint64_t>> bodies;
    std::vector<uint64_t> refused;
    size_t volumeSlots=0;
    bool pinnedOverflow=false;
};
// Resolve a full, bounded chart cohort. Auto spacing is intentionally
// conservative; callers requiring a finer lattice provide an explicit
// spacing and accept a budget refusal rather than an invisible LOD change.
CavePlanetDemandConfig resolvePlanetDemandLattice(const CavePlanetAnchor& anchor,CavePlanetDemandConfig cfg);
// Authoritative sampling is never artificially clipped to the chart box.
// Leave a real gradient halo and refuse charts exceeding the native budget.
std::set<ChunkKey3,KeyLess> planetInteriorKeys(const CavePlanetAnchor& anchor,const CavePlanetDemandConfig& input);
CavePlanetDemand selectPlanetCaveDemand(const CavePlanetAuthoritySet& set,
        const std::shared_ptr<const game::Surface>& surface,
        std::span<const CavePlanetObserver> observers,const std::set<uint64_t>& resident,
        const std::set<uint64_t>& pins,const CavePlanetDemandConfig& cfg);
} // namespace nemi::terraweave::caverns
